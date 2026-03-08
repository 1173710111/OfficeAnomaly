#pragma once

#include "GameplayTagContainer.h"

#include "AutoSaveProgressStageRow.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FAutoSaveProgressStageRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere)
	FGameplayTag TriggerAutoSaveProgressStage;
};