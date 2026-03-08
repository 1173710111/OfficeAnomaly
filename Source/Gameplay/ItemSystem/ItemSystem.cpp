#include "ItemSystem/ItemSystem.h"

#include "Misc/ScopeLock.h"

namespace Gameplay::ItemSystem
{
FPlayerState::FPlayerState(const int32 InitialHealth, const int32 InitialAttack)
    : Health(InitialHealth)
    , Attack(InitialAttack)
    , UsedItemCount(0)
{
}

void FPlayerState::AddHealth(const int32 Value)
{
    // 需求对应：多线程下保护共享状态，避免数据竞争。
    FScopeLock Lock(&Mutex);
    Health += Value;
}

void FPlayerState::AddAttack(const int32 Value)
{
    // 与 AddHealth 保持一致的加锁策略，避免竞态条件。
    FScopeLock Lock(&Mutex);
    Attack += Value;
}

void FPlayerState::MarkItemUsed()
{
    // 使用计数同样是共享可变状态，需要加锁保护。
    FScopeLock Lock(&Mutex);
    ++UsedItemCount;
}

void FPlayerState::Reset(const int32 InitialHealth, const int32 InitialAttack)
{
    FScopeLock Lock(&Mutex);
    Health = InitialHealth;
    Attack = InitialAttack;
    UsedItemCount = 0;
}

FItemSystemPlayerSnapshot FPlayerState::Snapshot() const
{
    // 读操作也在锁内完成，保证快照是一致视图。
    FScopeLock Lock(&Mutex);
    return FItemSystemPlayerSnapshot{Health, Attack, UsedItemCount};
}

FHealEffect::FHealEffect(const int32 InHealAmount)
    : HealAmount(InHealAmount)
{
}

void FHealEffect::Apply(FPlayerState& State) const
{
    State.AddHealth(HealAmount);
}

FAttackBoostEffect::FAttackBoostEffect(const int32 InAttackBonus)
    : AttackBonus(InAttackBonus)
{
}

void FAttackBoostEffect::Apply(FPlayerState& State) const
{
    State.AddAttack(AttackBonus);
}

FItem::FItem(const FName InName, const int32 InId, TSharedPtr<IItemEffect> InEffect)
    : Name(InName)
    , Id(InId)
    , Effect(MoveTemp(InEffect))
{
}

int32 FItem::GetId() const
{
    return Id;
}

FName FItem::GetName() const
{
    return Name;
}

void FItem::Use(FPlayerState& State) const
{
    // 需求对应：通过多态效果执行逻辑，之后统一记录使用次数。
    if (Effect)
    {
        Effect->Apply(State);
    }
    State.MarkItemUsed();
}

FWeaponItem::FWeaponItem(const FName InName, const int32 InId, TSharedPtr<IItemEffect> InEffect)
    : FItem(InName, InId, MoveTemp(InEffect))
{
}

TSharedPtr<FItem> FWeaponItem::Clone() const
{
    return MakeShared<FWeaponItem>(*this);
}

FPotionItem::FPotionItem(const FName InName, const int32 InId, TSharedPtr<IItemEffect> InEffect)
    : FItem(InName, InId, MoveTemp(InEffect))
{
}

TSharedPtr<FItem> FPotionItem::Clone() const
{
    return MakeShared<FPotionItem>(*this);
}

FItemFactory& FItemFactory::GetInstance()
{
    // 需求对应：单例入口，统一管理全局物品模板。
    static FItemFactory Instance;
    return Instance;
}

void FItemFactory::RegisterTemplate(const TSharedPtr<FItem>& TemplateItem)
{
    if (!TemplateItem)
    {
        return;
    }

    // 需求对应：模板表写操作加锁，保证并发安全。
    FScopeLock Lock(&Mutex);
    ItemTemplates[TemplateItem->GetId()] = TemplateItem;
}

TSharedPtr<FItem> FItemFactory::CreateItem(const int32 ItemId) const
{
    // 需求对应：模板表读操作加锁，并通过 Clone 生成运行时新对象。
    FScopeLock Lock(&Mutex);
    const TSharedPtr<FItem>* Found = ItemTemplates.Find(ItemId);
    if (Found == nullptr || !Found->IsValid())
    {
        return nullptr;
    }

    return (*Found)->Clone();
}

int32 FItemFactory::GetTemplateCount() const
{
    FScopeLock Lock(&Mutex);
    return ItemTemplates.Num();
}

void FItemFactory::ClearTemplatesForTest()
{
    FScopeLock Lock(&Mutex);
    ItemTemplates.Empty();
}

uint64 FPlayerInventory::AcquireItem(const int32 ItemId)
{
    // 先从工厂创建物品，再进入背包临界区，减少锁持有时间。
    TSharedPtr<FItem> NewItem = FItemFactory::GetInstance().CreateItem(ItemId);
    if (!NewItem)
    {
        return 0;
    }

    FScopeLock Lock(&Mutex);
    const uint64 NewHandle = NextHandle++;
    OwnedItems.Emplace(NewHandle, MoveTemp(NewItem));
    return NewHandle;
}

bool FPlayerInventory::UseItem(const uint64 ItemHandle, FPlayerState& State)
{
    TSharedPtr<FItem> ItemToUse;
    {
        // 仅在查找/移除时持锁，降低锁竞争。
        FScopeLock Lock(&Mutex);
        TSharedPtr<FItem>* Found = OwnedItems.Find(ItemHandle);
        if (Found == nullptr || !Found->IsValid())
        {
            return false;
        }

        ItemToUse = *Found;
        // 语义约束：使用即消耗。
        OwnedItems.Remove(ItemHandle);
    }

    ItemToUse->Use(State);
    return true;
}

int32 FPlayerInventory::GetItemCount() const
{
    FScopeLock Lock(&Mutex);
    return OwnedItems.Num();
}

void FPlayerInventory::Reset()
{
    FScopeLock Lock(&Mutex);
    NextHandle = 1;
    OwnedItems.Empty();
}

FItemSystemRuntime::FItemSystemRuntime(const int32 InitialHealth, const int32 InitialAttack)
    : PlayerState(InitialHealth, InitialAttack)
{
}

uint64 FItemSystemRuntime::AcquireItem(const int32 ItemId)
{
    return Inventory.AcquireItem(ItemId);
}

bool FItemSystemRuntime::UseItem(const uint64 ItemHandle)
{
    return Inventory.UseItem(ItemHandle, PlayerState);
}

int32 FItemSystemRuntime::GetItemCount() const
{
    return Inventory.GetItemCount();
}

FItemSystemPlayerSnapshot FItemSystemRuntime::GetSnapshot() const
{
    return PlayerState.Snapshot();
}

void FItemSystemRuntime::ResetPlayerState(const int32 InitialHealth, const int32 InitialAttack)
{
    PlayerState.Reset(InitialHealth, InitialAttack);
    Inventory.Reset();
}
} // namespace Gameplay::ItemSystem

void UItemSystemSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
    Super::Initialize(Collection);
    Runtime = MakeUnique<Gameplay::ItemSystem::FItemSystemRuntime>();
    RegisterDefaultTemplates();
}

void UItemSystemSubsystem::RegisterDefaultTemplates()
{
    using namespace Gameplay::ItemSystem;

    FItemFactory& Factory = FItemFactory::GetInstance();
    Factory.ClearTemplatesForTest();

    Factory.RegisterTemplate(MakeShared<FWeaponItem>(
        TEXT("LongSword"),
        1001,
        MakeShared<FAttackBoostEffect>(3)));

    Factory.RegisterTemplate(MakeShared<FPotionItem>(
        TEXT("HealthPotion"),
        2001,
        MakeShared<FHealEffect>(10)));
}

bool UItemSystemSubsystem::RegisterWeaponTemplate(const FName ItemName, const int32 ItemId, const int32 AttackBonus)
{
    if (ItemName.IsNone() || ItemId <= 0)
    {
        return false;
    }

    Gameplay::ItemSystem::FItemFactory::GetInstance().RegisterTemplate(
        MakeShared<Gameplay::ItemSystem::FWeaponItem>(
            ItemName,
            ItemId,
            MakeShared<Gameplay::ItemSystem::FAttackBoostEffect>(AttackBonus)));
    return true;
}

bool UItemSystemSubsystem::RegisterPotionTemplate(const FName ItemName, const int32 ItemId, const int32 HealAmount)
{
    if (ItemName.IsNone() || ItemId <= 0)
    {
        return false;
    }

    Gameplay::ItemSystem::FItemFactory::GetInstance().RegisterTemplate(
        MakeShared<Gameplay::ItemSystem::FPotionItem>(
            ItemName,
            ItemId,
            MakeShared<Gameplay::ItemSystem::FHealEffect>(HealAmount)));
    return true;
}

int64 UItemSystemSubsystem::AcquireItem(const int32 ItemId)
{
    return Runtime.IsValid() ? static_cast<int64>(Runtime->AcquireItem(ItemId)) : 0;
}

bool UItemSystemSubsystem::UseItem(const int64 ItemHandle)
{
    if (!Runtime.IsValid() || ItemHandle <= 0)
    {
        return false;
    }

    return Runtime->UseItem(static_cast<uint64>(ItemHandle));
}

int32 UItemSystemSubsystem::GetInventoryCount() const
{
    return Runtime.IsValid() ? Runtime->GetItemCount() : 0;
}

FItemSystemPlayerSnapshot UItemSystemSubsystem::GetPlayerSnapshot() const
{
    return Runtime.IsValid() ? Runtime->GetSnapshot() : FItemSystemPlayerSnapshot{};
}

void UItemSystemSubsystem::ResetPlayerState(const int32 InitialHealth, const int32 InitialAttack)
{
    if (!Runtime.IsValid())
    {
        Runtime = MakeUnique<Gameplay::ItemSystem::FItemSystemRuntime>(InitialHealth, InitialAttack);
        return;
    }

    Runtime->ResetPlayerState(InitialHealth, InitialAttack);
}
