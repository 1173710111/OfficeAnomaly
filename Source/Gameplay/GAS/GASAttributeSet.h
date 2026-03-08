#pragma once

#include "CoreMinimal.h"
#include "AttributeSet.h"
#include "AbilitySystemComponent.h"
#include "GASAttributeSet.generated.h"

UCLASS()
class UGASAttributeSet : public UAttributeSet
{
	GENERATED_BODY()

public:
	UGASAttributeSet();

	virtual void GetLifetimeReplicatedProps(TArray<FLifetimeProperty>& OutLifetimeProps) const override;
	virtual void PreAttributeChange(const FGameplayAttribute& Attribute, float& NewValue) override;
	virtual void PostGameplayEffectExecute(const FGameplayEffectModCallbackData& Data) override;

	ATTRIBUTE_ACCESSORS(UGASAttributeSet, Health)
	ATTRIBUTE_ACCESSORS(UGASAttributeSet, MaxHealth)
	ATTRIBUTE_ACCESSORS(UGASAttributeSet, Damage)
	ATTRIBUTE_ACCESSORS(UGASAttributeSet, HealRate)
	ATTRIBUTE_ACCESSORS(UGASAttributeSet, HealPendingTime)

protected:
	UFUNCTION()
	void OnRep_Health(const FGameplayAttributeData& OldHealth);

	UFUNCTION()
	void OnRep_MaxHealth(const FGameplayAttributeData& OldMaxHealth);

	UFUNCTION()
	void OnRep_Damage(const FGameplayAttributeData& OldDamage);

	void ClampAttribute(const FGameplayAttribute& Attribute, float& NewValue) const;

protected:
	// 当前生命值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Health, Category = "Attributes", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData Health;

	// 最大生命值
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_MaxHealth, Category = "Attributes", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData MaxHealth;

	// 伤害值（临时属性，用于计算）
	UPROPERTY(BlueprintReadOnly, ReplicatedUsing = OnRep_Damage, Category = "Attributes", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData Damage;

	// 治疗速率
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData HealRate;

	// 受伤后治疗等待时间
	UPROPERTY(BlueprintReadOnly, Category = "Attributes", Meta = (AllowPrivateAccess = true))
	FGameplayAttributeData HealPendingTime;
};