#pragma once

#include "GameplayTagContainer.h"
#include "PlayerCheckPointTable.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FPlayerCheckPointConfigRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere)
	FName PlayerCheckPointTag;

	UPROPERTY(EditAnywhere)
	FGameplayTag ActiveProgressStage;
};