#pragma once

#include "CoreMinimal.h"
#include "GASAbilityBase.h"
#include "GASShootAbility.generated.h"

UCLASS()
class UGASShootAbility : public UGASAbilityBase
{
	GENERATED_BODY()

public:
	UGASShootAbility();

protected:
	virtual void ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData) override;

	// 执行射击
	UFUNCTION(BlueprintCallable, Category = "Ability")
	virtual void Shoot();

	// 检测命中
	UFUNCTION(BlueprintCallable, Category = "Ability")
	virtual bool PerformLineTrace(FHitResult& OutHitResult);

	// 应用伤害
	UFUNCTION(BlueprintCallable, Category = "Ability")
	virtual void ApplyDamageToTarget(AActor* Target, const FHitResult& HitResult);

	// 播放射击特效
	UFUNCTION(BlueprintCallable, Category = "Ability", BlueprintImplementableEvent)
	void OnShootStarted();

	// 播放命中特效
	UFUNCTION(BlueprintCallable, Category = "Ability", BlueprintImplementableEvent)
	void OnTargetHit(const FHitResult& HitResult);

	// 播放未命中特效
	UFUNCTION(BlueprintCallable, Category = "Ability", BlueprintImplementableEvent)
	void OnMiss(const FVector& TraceEnd);

protected:
	// 射击伤害
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability|Shoot")
	float ShootDamage;

	// 射击检测半径
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability|Shoot")
	float TraceRadius;

	// 是否从摄像机射线检测
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability|Shoot")
	bool bUseCameraTrace;

	// 射击音效
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability|Shoot")
	class USoundBase* ShootSound;

	// 射击粒子特效
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability|Shoot")
	class UParticleSystem* ShootParticle;

	// 命中粒子特效
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Ability|Shoot")
	class UParticleSystem* HitParticle;

private:
	// 存储射线检测的命中结果
	FHitResult CachedHitResult;
};