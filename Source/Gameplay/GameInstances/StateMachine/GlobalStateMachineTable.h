#pragma once

#include "GameplayTagContainer.h"
#include "SMInstance.h"
#include "GlobalStateMachineTable.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FGlobalStateMachineConfigRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere)
	bool bIsEnabled = true;
	
	UPROPERTY(EditAnywhere)
	FGameplayTag StateMachineTag;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<USMInstance> StateMachine;
};