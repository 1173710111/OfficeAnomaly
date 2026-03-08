#pragma once
#include "BattleTypes.h"
#include "GameplayTagContainer.h"
#include "Global/GlobalMessageEvents.h"

#include "BattleComponent.generated.h"

UCLASS(Blueprintable, BlueprintType, meta=(BlueprintSpawnableComponent, DisplayName = "Battle  Component"))
class UBattleComponent : public UActorComponent
{
	GENERATED_UCLASS_BODY()

	UPROPERTY(Transient)
	FBattleDataCollection BattleData;

protected:
	UPROPERTY(EditAnywhere)
	FBattleAttributeConfig BattleAttributeConfig;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	FWeaponConfig WeaponConfig;

	UPROPERTY(Transient)
	float HealPendingTime;

private:
	UFUNCTION(BlueprintCallable)
	bool CanAttack();
	UFUNCTION(BlueprintCallable)
	void DoAttack();
	UFUNCTION(BlueprintCallable)
	void AttackTarget(AActor* Target);
public:
	UFUNCTION(BlueprintCallable)
	void BeAttacked(FBattleAttackInfo AttackInfo);
private:
	UFUNCTION(BlueprintCallable)
	void Dead();
	void OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld);
	UFUNCTION(BlueprintCallable)
	void ResetWeaponReturnToRelaxTimer();
	
public:
	UFUNCTION(BlueprintCallable)
	bool HasState(EBattleStateType BattleState) const;
	UFUNCTION(BlueprintCallable)
	void SetState(EBattleStateType BattleState, bool bIsEnabled);

	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};