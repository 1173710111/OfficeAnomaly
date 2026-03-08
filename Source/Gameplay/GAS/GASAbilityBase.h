#pragma once

#include "CoreMinimal.h"
#include "Abilities/GameplayAbility.h"
#include "GASAbilityBase.generated.h"

UCLASS()
class UGASAbilityBase : public UGameplayAbility
{
    GENERATED_BODY()

public:
    UGASAbilityBase();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
    bool bNeedAim;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
    float AttackRange;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
    float CooldownDuration;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability")
    float Cost;

protected:
    virtual void ActivateAbility(
        FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        FGameplayAbilityActivationInfo ActivationInfo,
        const FGameplayEventData* TriggerEventData) override;

    virtual void EndAbility(
        FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        FGameplayAbilityActivationInfo ActivationInfo,
        bool bReplicateEndAbility,
        bool bWasCancelled) override;

    virtual bool CanActivateAbility(
        FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        const FGameplayTagContainer* SourceTags,
        const FGameplayTagContainer* TargetTags,
        FGameplayTagContainer* OptionalRelevantTags) const override;

    // 参数含 FGameplayAbilityActorInfo*，不应暴露为 UFUNCTION。
    virtual void ApplyCost(
        FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        FGameplayAbilityActivationInfo ActivationInfo);

    // 参数含 FGameplayAbilityActorInfo*，不应暴露为 UFUNCTION。
    virtual void ApplyCooldown(
        FGameplayAbilitySpecHandle Handle,
        const FGameplayAbilityActorInfo* ActorInfo,
        FGameplayAbilityActivationInfo ActivationInfo);

    UFUNCTION(BlueprintCallable, Category = "Ability")
    virtual AActor* GetCurrentTarget() const;
};
