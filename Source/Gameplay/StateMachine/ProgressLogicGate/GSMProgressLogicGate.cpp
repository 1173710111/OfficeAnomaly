#include "GSMProgressLogicGate.h"

#include "GSMProgressLogicGateInterface.h"
#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"

bool UGSMProgressLogicGate::ShouldSwitchToEnabled() const
{
	const bool isConditionMet = UGameplayProgressSubsystem::Get(this).CheckGameplayProgressCompositeCondition(GameplayProgressCondition);
	return !(isConditionMet ^ bEnableOnProgressConditionsMet);
}

void UGSMProgressLogicGate::OnSwitchToEnabled()
{
	UObject* Context = GetContext();
	if (Context->Implements<UGSMProgressLogicGateInterface>())
	{
		IGSMProgressLogicGateInterface::Execute_OnProgressLogicGateEnabled(Context);
	}
}

void UGSMProgressLogicGate::OnSwitchToDisabled()
{
	UObject* Context = GetContext();
	if (Context->Implements<UGSMProgressLogicGateInterface>())
	{
		IGSMProgressLogicGateInterface::Execute_OnProgressLogicGateDisabled(Context);
	}
}

void UGSMProgressLogicGate::OnStateMachineStateChanged_Implementation(const FSMStateInfo& ToState,
	const FSMStateInfo& FromState)
{
	Super::OnStateMachineStateChanged_Implementation(ToState, FromState);
	if (ToState.NodeGuid == EnabledNodeGuid)
	{
		OnSwitchToEnabled();
	}
	else if (ToState.NodeGuid == DisabledNodeGuid)
	{
		OnSwitchToDisabled();
	}
}

void UGSMProgressLogicGate::Initialize(UObject* Context)
{
	Super::Initialize(Context);
	
	for (auto& Condition : GameplayProgressCondition.Conditions)
	{
		RegisterObservedProgressStageTags(Condition.CheckStagesReached);
		RegisterObservedProgressStageTags(Condition.CheckStagesNotReached);
	}
}
