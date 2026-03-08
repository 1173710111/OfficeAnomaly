#pragma once
#include "GameplayTagContainer.h"
#include "UITaskGuideEventTable.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FUITaskGuideEventConfigRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere)
	FGameplayTag TriggerProgressStage;
	
	UPROPERTY(EditAnywhere)
	FString TaskGuideText;
};