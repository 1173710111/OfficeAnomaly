#pragma once
#include "GameplayTagContainer.h"

#include "UIMainProgressEventTable.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FUIMainProgressEventConfigRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere)
	FGameplayTag TriggerProgressStage;
	
	UPROPERTY(EditAnywhere)
	FString EventText;

	UPROPERTY(EditAnywhere)
	float EventTextShowTime = 5.f;
};