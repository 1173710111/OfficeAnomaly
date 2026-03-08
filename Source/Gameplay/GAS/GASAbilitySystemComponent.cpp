#include "GASAbilitySystemComponent.h"
#include "AbilitySystemGlobals.h"
#include "GameplayEffect.h"
#include "GameplayEffectTypes.h"
#include "GameplayAbility.h"

UGASAbilitySystemComponent::UGASAbilitySystemComponent()
{
	// 设置初始化策略
	InitAbilityActorInfo(FGameplayAbilityActorInfo());
}

void UGASAbilitySystemComponent::InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor)
{
	Super::InitAbilityActorInfo(InOwnerActor, InAvatarActor);

	// 可以在这里进行额外的初始化
}

bool UGASAbilitySystemComponent::TryActivateAbilityByTag(const FGameplayTagContainer& AbilityTags, bool bAllowRemoteActivation)
{
	// 查找匹配标签的技能
	FGameplayAbilitySpec* MatchingAbilitySpec = nullptr;

	for (FGameplayAbilitySpec& Spec : ActivatableAbilities)
	{
		if (Spec.Ability && Spec.Ability->AbilityTags.HasAny(AbilityTags))
		{
			MatchingAbilitySpec = &Spec;
			break;
		}
	}

	if (MatchingAbilitySpec)
	{
		return TryActivateAbility(MatchingAbilitySpec->Handle, bAllowRemoteActivation);
	}

	return false;
}

FGameplayTagContainer UGASAbilitySystemComponent::GetActiveAbilityTags() const
{
	return ActiveAbilityTags;
}

void UGASAbilitySystemComponent::CancelAbilitiesByTag(const FGameplayTagContainer& AbilityTags)
{
	TArray<FGameplayAbilitySpecHandle> AbilitiesToCancel;

	// 查找所有匹配标签的技能
	for (const FGameplayAbilitySpec& Spec : ActivatableAbilities)
	{
		if (Spec.Ability && Spec.Ability->AbilityTags.HasAny(AbilityTags))
		{
			if (Spec.IsActive())
			{
				AbilitiesToCancel.Add(Spec.Handle);
			}
		}
	}

	// 取消这些技能
	for (const FGameplayAbilitySpecHandle& Handle : AbilitiesToCancel)
	{
		CancelAbility(Handle);
	}
}

bool UGASAbilitySystemComponent::HasAllMatchingGameplayTags(const FGameplayTagContainer& Tags) const
{
	if (Tags.IsEmpty())
	{
		return true;
	}

	return HasAllMatchingGameplayTags(Tags);
}

bool UGASAbilitySystemComponent::HasAnyMatchingGameplayTags(const FGameplayTagContainer& Tags) const
{
	if (Tags.IsEmpty())
	{
		return true;
	}

	return HasAnyMatchingGameplayTags(Tags);
}

void UGASAbilitySystemComponent::AddLooseGameplayTag(const FGameplayTag& Tag)
{
	if (!Tag.IsValid())
	{
		return;
	}

	AddLooseGameplayTag(Tag);
}

void UGASAbilitySystemComponent::RemoveLooseGameplayTag(const FGameplayTag& Tag)
{
	if (!Tag.IsValid())
	{
		return;
	}

	RemoveLooseGameplayTag(Tag);
}

void UGASAbilitySystemComponent::OnAbilityActivated(const FGameplayAbilitySpecHandle Handle, const UGameplayAbility* Ability)
{
	Super::OnAbilityActivated(Handle, Ability);

	if (Ability)
	{
		// 添加技能标签到激活列表
		ActiveAbilityTags.AppendTags(Ability->AbilityTags);
	}
}

void UGASAbilitySystemComponent::OnAbilityCancelled(const FGameplayAbilitySpecHandle Handle, const UGameplayAbility* Ability)
{
	Super::OnAbilityCancelled(Handle, Ability);

	if (Ability)
	{
		// 从激活列表移除技能标签
		ActiveAbilityTags.RemoveTags(Ability->AbilityTags);
	}
}

void UGASAbilitySystemComponent::OnAbilityEnded(const FGameplayAbilitySpecHandle Handle, const UGameplayAbility* Ability)
{
	Super::OnAbilityEnded(Handle, Ability);

	if (Ability)
	{
		// 从激活列表移除技能标签
		ActiveAbilityTags.RemoveTags(Ability->AbilityTags);
	}
}