#pragma once

#include "GameplayTagContainer.h"
#include "GameplayProgressConditionTypes.generated.h"

UENUM(BlueprintType)
enum class EGameplayProgressConditionLogicMode : uint8
{
	/** logic op: AND */
	And,
	/** logic op: OR */
	Or,
};

USTRUCT(BlueprintType)
struct FGameplayProgressCondition
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	EGameplayProgressConditionLogicMode LogicMode;
	
	UPROPERTY(EditAnywhere)
	TArray<FGameplayTag> CheckStagesReached;
	
	UPROPERTY(EditAnywhere)
	TArray<FGameplayTag> CheckStagesNotReached;
};

USTRUCT(BlueprintType)
struct FGameplayProgressCompositeCondition
{
	GENERATED_BODY()
	
	UPROPERTY(EditAnywhere)
	EGameplayProgressConditionLogicMode LogicMode;
	
	UPROPERTY(EditAnywhere)
	TArray<FGameplayProgressCondition> Conditions;
};

