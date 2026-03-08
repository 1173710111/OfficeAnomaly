#pragma once

#include "GameInstances/GameplayProgress/GameplayProgressConditionTypes.h"
#include "StateMachine/SMGameplayInstance.h"
#include "GSMProgressLogicGate.generated.h"

UCLASS(Blueprintable, BlueprintType)
class UGSMProgressLogicGate : public USMGameplayInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere)
	bool bEnableOnProgressConditionsMet = true;

	UPROPERTY(EditAnywhere)
	FGameplayProgressCompositeCondition GameplayProgressCondition;

protected:
	UPROPERTY(EditDefaultsOnly)
	FGuid EnabledNodeGuid;
	UPROPERTY(EditDefaultsOnly)
	FGuid DisabledNodeGuid;

	UFUNCTION(BlueprintPure)
	bool ShouldSwitchToEnabled() const;
	UFUNCTION(BlueprintCallable)
	void OnSwitchToEnabled();
	UFUNCTION(BlueprintCallable)
	void OnSwitchToDisabled();
	
	virtual void OnStateMachineStateChanged_Implementation(const FSMStateInfo& ToState, const FSMStateInfo& FromState) override;
public:
	virtual void Initialize(UObject* Context) override;
};
