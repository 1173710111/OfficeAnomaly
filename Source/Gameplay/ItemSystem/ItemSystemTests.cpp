#include "ItemSystem/ItemSystem.h"

#include "Misc/AutomationTest.h"

#include <cassert>
#include <thread>
#include <vector>

namespace Gameplay::ItemSystem
{
class FShieldItem final : public FItem
{
public:
    FShieldItem(const FName InName, const int32 InId, TSharedPtr<IItemEffect> InEffect)
        : FItem(InName, InId, MoveTemp(InEffect))
    {
    }

    TSharedPtr<FItem> Clone() const override
    {
        return MakeShared<FShieldItem>(*this);
    }
};

static void RegisterDefaultTemplates()
{
    FItemFactory& Factory = FItemFactory::GetInstance();
    // 需求对应：每个测试前重置单例模板表，避免测试间相互污染。
    Factory.ClearTemplatesForTest();

    Factory.RegisterTemplate(
        MakeShared<FWeaponItem>(TEXT("LongSword"), 1001, MakeShared<FAttackBoostEffect>(3)));
    Factory.RegisterTemplate(
        MakeShared<FPotionItem>(TEXT("HealthPotion"), 2001, MakeShared<FHealEffect>(10)));
}

static void TestFactoryAndPolymorphism()
{
    RegisterDefaultTemplates();
    FItemFactory& Factory = FItemFactory::GetInstance();
    assert(Factory.GetTemplateCount() == 2);

    TSharedPtr<FItem> ItemA = Factory.CreateItem(1001);
    TSharedPtr<FItem> ItemB = Factory.CreateItem(1001);
    assert(ItemA != nullptr);
    assert(ItemB != nullptr);
    // 面试点：原型模式会返回独立实例，而不是同一对象引用。
    assert(ItemA != ItemB);

    // 面试点：通过注册新派生类模板实现动态扩展，无需修改工厂逻辑。
    Factory.RegisterTemplate(
        MakeShared<FShieldItem>(TEXT("Shield"), 3001, MakeShared<FHealEffect>(1)));
    assert(Factory.GetTemplateCount() == 3);
    assert(Factory.CreateItem(3001) != nullptr);
}

static void TestConcurrentAcquireAndUse()
{
    RegisterDefaultTemplates();

    constexpr int32 ThreadCount = 8;
    constexpr int32 LoopPerThread = 200;
    constexpr int32 BaseHealth = 100;
    constexpr int32 BaseAttack = 10;

    FPlayerState State(BaseHealth, BaseAttack);
    FPlayerInventory Inventory;

    std::vector<std::thread> Workers;
    Workers.reserve(ThreadCount);

    for (int32 Index = 0; Index < ThreadCount; ++Index)
    {
        Workers.emplace_back([&Inventory, &State]()
        {
            // 需求对应：并发执行“获取 + 使用”工作负载。
            for (int32 Loop = 0; Loop < LoopPerThread; ++Loop)
            {
                const uint64 WeaponHandle = Inventory.AcquireItem(1001);
                const uint64 PotionHandle = Inventory.AcquireItem(2001);

                assert(WeaponHandle != 0);
                assert(PotionHandle != 0);

                const bool bWeaponUsed = Inventory.UseItem(WeaponHandle, State);
                const bool bPotionUsed = Inventory.UseItem(PotionHandle, State);
                assert(bWeaponUsed);
                assert(bPotionUsed);
            }
        });
    }

    for (std::thread& Worker : Workers)
    {
        Worker.join();
    }

    const FItemSystemPlayerSnapshot Snapshot = State.Snapshot();
    const int32 TotalUseCount = ThreadCount * LoopPerThread * 2;
    const int32 ExpectedAttack = BaseAttack + ThreadCount * LoopPerThread * 3;
    const int32 ExpectedHealth = BaseHealth + ThreadCount * LoopPerThread * 10;

    // 需求对应：用确定性断言验证功能正确性与线程安全。
    assert(Snapshot.UsedItemCount == TotalUseCount);
    assert(Snapshot.Attack == ExpectedAttack);
    assert(Snapshot.Health == ExpectedHealth);
    assert(Inventory.GetItemCount() == 0);
}

bool RunItemSystemTests()
{
    TestFactoryAndPolymorphism();
    TestConcurrentAcquireAndUse();
    return true;
}
} // namespace Gameplay::ItemSystem

#if WITH_DEV_AUTOMATION_TESTS
IMPLEMENT_SIMPLE_AUTOMATION_TEST(
    FItemSystemAutomationTest,
    "Gameplay.ItemSystem.Core",
    EAutomationTestFlags::EditorContext | EAutomationTestFlags::EngineFilter)

bool FItemSystemAutomationTest::RunTest(const FString& Parameters)
{
    const bool bPassed = Gameplay::ItemSystem::RunItemSystemTests();
    TestTrue(TEXT("ItemSystem core tests should pass"), bPassed);
    return bPassed;
}
#endif
