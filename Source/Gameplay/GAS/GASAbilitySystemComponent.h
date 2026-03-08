#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GASAbilitySystemComponent.generated.h"

UCLASS()
class UGASAbilitySystemComponent : public UAbilitySystemComponent
{
	GENERATED_BODY()

public:
	UGASAbilitySystemComponent();

	// 尝试激活技能（带标签）
	UFUNCTION(BlueprintCallable, Category = "Ability")
	bool TryActivateAbilityByTag(const FGameplayTagContainer& AbilityTags, bool bAllowRemoteActivation = true);

	// 获取所有激活的技能标签
	UFUNCTION(BlueprintCallable, Category = "Ability")
	FGameplayTagContainer GetActiveAbilityTags() const;

	// 取消所有指定标签的技能
	UFUNCTION(BlueprintCallable, Category = "Ability")
	void CancelAbilitiesByTag(const FGameplayTagContainer& AbilityTags);

	// 检查是否拥有所有指定标签
	UFUNCTION(BlueprintCallable, Category = "Ability")
	bool HasAllMatchingGameplayTags(const FGameplayTagContainer& Tags) const;

	// 检查是否拥有任意指定标签
	UFUNCTION(BlueprintCallable, Category = "Ability")
	bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& Tags) const;

	// 添加标签
	UFUNCTION(BlueprintCallable, Category = "Ability")
	void AddLooseGameplayTag(const FGameplayTag& Tag);

	// 移除标签
	UFUNCTION(BlueprintCallable, Category = "Ability")
	void RemoveLooseGameplayTag(const FGameplayTag& Tag);

protected:
	virtual void InitAbilityActorInfo(AActor* InOwnerActor, AActor* InAvatarActor) override;

	// 当技能被激活时调用
	virtual void OnAbilityActivated(const FGameplayAbilitySpecHandle Handle, const UGameplayAbility* Ability) override;

	// 当技能被取消时调用
	virtual void OnAbilityCancelled(const FGameplayAbilitySpecHandle Handle, const UGameplayAbility* Ability) override;

	// 当技能结束时调用
	virtual void OnAbilityEnded(const FGameplayAbilitySpecHandle Handle, const UGameplayAbility* Ability) override;

protected:
	// 存储激活的技能标签
	UPROPERTY(Transient)
	FGameplayTagContainer ActiveAbilityTags;
};