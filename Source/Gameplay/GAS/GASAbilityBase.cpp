#include "GASAbilityBase.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"

UGASAbilityBase::UGASAbilityBase()
{
	// 设置默认值
	bNeedAim = false;
	AttackRange = 3000.0f;
	CooldownDuration = 0.0f;
	Cost = 0.0f;

	// 设置能力类型
	InstancingPolicy = EGameplayAbilityInstancingPolicy::InstancedPerActor;
	NetExecutionPolicy = EGameplayAbilityNetExecutionPolicy::LocalPredicted;
}

void UGASAbilityBase::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UGASAbilityBase::EndAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, bool bReplicateEndAbility, bool bWasCancelled)
{
	Super::EndAbility(Handle, ActorInfo, ActivationInfo, bReplicateEndAbility, bWasCancelled);
}

bool UGASAbilityBase::CanActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayTagContainer* SourceTags, const FGameplayTagContainer* TargetTags, FGameplayTagContainer* OptionalRelevantTags) const
{
	if (!Super::CanActivateAbility(Handle, ActorInfo, SourceTags, TargetTags, OptionalRelevantTags))
	{
		return false;
	}

	// 检查是否需要瞄准
	if (bNeedAim)
	{
		// 检查是否处于瞄准状态
		if (ActorInfo->AbilitySystemComponent)
		{
			FGameplayTagContainer AimingTag;
			AimingTag.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Aiming")));
			if (!ActorInfo->AbilitySystemComponent->HasAllMatchingGameplayTags(AimingTag))
			{
				return false;
			}
		}
	}

	return true;
}

void UGASAbilityBase::ApplyCost(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	if (Cost <= 0.0f)
	{
		return;
	}

	// 这里可以应用技能消耗，比如消耗法力值等
	// 示例：如果需要消耗属性，可以在这里实现
}

void UGASAbilityBase::ApplyCooldown(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo)
{
	if (CooldownDuration <= 0.0f)
	{
		return;
	}

	// 冷却时间通过GameplayEffect应用
	// 在蓝图中配置CooldownGameplayEffectClass
}

AActor* UGASAbilityBase::GetCurrentTarget() const
{
	if (!CurrentActorInfo)
	{
		return nullptr;
	}

	return CurrentActorInfo->AvatarActor.Get();
}