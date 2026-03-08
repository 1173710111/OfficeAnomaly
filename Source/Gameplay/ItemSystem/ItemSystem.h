#pragma once

#include "CoreMinimal.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "ItemSystem.generated.h"

USTRUCT(BlueprintType)
struct GAMEPLAY_API FItemSystemPlayerSnapshot
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly)
    int32 Health = 0;

    UPROPERTY(BlueprintReadOnly)
    int32 Attack = 0;

    UPROPERTY(BlueprintReadOnly)
    int32 UsedItemCount = 0;
};

UENUM(BlueprintType)
enum class EItemTemplateType : uint8
{
    Weapon,
    Potion,
    Custom
};

namespace Gameplay::ItemSystem
{
// 需求对应：玩家状态在多线程下可安全读写，供物品效果修改。
class FPlayerState
{
public:
    FPlayerState(int32 InitialHealth, int32 InitialAttack);

    void AddHealth(int32 Value);
    void AddAttack(int32 Value);
    void MarkItemUsed();
    void Reset(int32 InitialHealth, int32 InitialAttack);
    FItemSystemPlayerSnapshot Snapshot() const;

private:
    // 需求对应：使用 Unreal 的互斥锁方案（FCriticalSection + FScopeLock）。
    mutable FCriticalSection Mutex;
    int32 Health;
    int32 Attack;
    int32 UsedItemCount;
};

class IItemEffect
{
public:
    virtual ~IItemEffect() = default;
    // 需求对应：多态扩展点；新增效果时实现该接口即可。
    virtual void Apply(FPlayerState& State) const = 0;
};

class FHealEffect final : public IItemEffect
{
public:
    explicit FHealEffect(int32 InHealAmount);
    void Apply(FPlayerState& State) const override;

private:
    int32 HealAmount;
};

class FAttackBoostEffect final : public IItemEffect
{
public:
    explicit FAttackBoostEffect(int32 InAttackBonus);
    void Apply(FPlayerState& State) const override;

private:
    int32 AttackBonus;
};

class FItem
{
public:
    // 需求对应：物品基类包含名称、ID、使用效果。
    FItem(FName InName, int32 InId, TSharedPtr<IItemEffect> InEffect);
    virtual ~FItem() = default;

    int32 GetId() const;
    FName GetName() const;

    virtual void Use(FPlayerState& State) const;
    // 需求对应：原型模式入口，工厂通过 Clone 从模板创建实例。
    virtual TSharedPtr<FItem> Clone() const = 0;

protected:
    FName Name;
    int32 Id;
    TSharedPtr<IItemEffect> Effect;
};

class FWeaponItem final : public FItem
{
public:
    FWeaponItem(FName InName, int32 InId, TSharedPtr<IItemEffect> InEffect);
    TSharedPtr<FItem> Clone() const override;
};

class FPotionItem final : public FItem
{
public:
    FPotionItem(FName InName, int32 InId, TSharedPtr<IItemEffect> InEffect);
    TSharedPtr<FItem> Clone() const override;
};

class FItemFactory
{
public:
    // 需求对应：单例模式工厂。
    static FItemFactory& GetInstance();

    void RegisterTemplate(const TSharedPtr<FItem>& TemplateItem);
    TSharedPtr<FItem> CreateItem(int32 ItemId) const;
    int32 GetTemplateCount() const;
    void ClearTemplatesForTest();

private:
    FItemFactory() = default;

    mutable FCriticalSection Mutex;
    // 需求对应：模板容器（Unreal 接入后用 TMap，对应 unordered_map 的键值存储）。
    TMap<int32, TSharedPtr<FItem>> ItemTemplates;
};

class FPlayerInventory
{
public:
    // 需求对应：支持并发获取与使用物品，且保证线程安全。
    uint64 AcquireItem(int32 ItemId);
    bool UseItem(uint64 ItemHandle, FPlayerState& State);
    int32 GetItemCount() const;
    void Reset();

private:
    mutable FCriticalSection Mutex;
    uint64 NextHandle = 1;
    TMap<uint64, TSharedPtr<FItem>> OwnedItems;
};

class FItemSystemRuntime
{
public:
    FItemSystemRuntime(int32 InitialHealth = 100, int32 InitialAttack = 10);

    uint64 AcquireItem(int32 ItemId);
    bool UseItem(uint64 ItemHandle);
    int32 GetItemCount() const;
    FItemSystemPlayerSnapshot GetSnapshot() const;
    void ResetPlayerState(int32 InitialHealth, int32 InitialAttack);

private:
    FPlayerState PlayerState;
    FPlayerInventory Inventory;
};

GAMEPLAY_API bool RunItemSystemTests();
} // namespace Gameplay::ItemSystem

UCLASS(BlueprintType)
class GAMEPLAY_API UItemSystemSubsystem : public UGameInstanceSubsystem
{
    GENERATED_BODY()

public:
    virtual void Initialize(FSubsystemCollectionBase& Collection) override;

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    void RegisterDefaultTemplates();

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    bool RegisterWeaponTemplate(FName ItemName, int32 ItemId, int32 AttackBonus);

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    bool RegisterPotionTemplate(FName ItemName, int32 ItemId, int32 HealAmount);

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    int64 AcquireItem(int32 ItemId);

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    bool UseItem(int64 ItemHandle);

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    int32 GetInventoryCount() const;

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    FItemSystemPlayerSnapshot GetPlayerSnapshot() const;

    UFUNCTION(BlueprintCallable, Category="ItemSystem")
    void ResetPlayerState(int32 InitialHealth = 100, int32 InitialAttack = 10);

private:
    TUniquePtr<Gameplay::ItemSystem::FItemSystemRuntime> Runtime;
};
