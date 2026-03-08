#pragma once
#include "Components/Battle/BattleTypes.h"

#include "BattleInterface.generated.h"

/**
 * Actor interface providing a gameplay GUID as identifier for save/load and other persistence-related operations.
 * Only applicable to Actor classes.
 */
UINTERFACE()
class UBattleInterface : public UInterface
{
	GENERATED_BODY()
};

class IBattleInterface
{
	GENERATED_BODY()

protected:
	UFUNCTION(BlueprintNativeEvent)
	void BeAttacked(FBattleAttackInfo AttackInfo);
	
	UFUNCTION(BlueprintNativeEvent)
	void HitTarget(bool HitEnemy, FVector HitLocation);
	
	UFUNCTION(BlueprintNativeEvent)
	void Shoot(FVector Direction, float Range);
	
	UFUNCTION(BlueprintNativeEvent)
	void Dead();
	
	UFUNCTION(BlueprintNativeEvent)
	void OnSetBattleState(EBattleStateType BattleState, bool bIsEnabled);
};