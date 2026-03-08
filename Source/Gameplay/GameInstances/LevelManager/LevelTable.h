#pragma once

#include "GameplayTagContainer.h"

#include "LevelTable.generated.h"

USTRUCT(Blueprintable, BlueprintType)
struct FLevelConfigRow : public FTableRowBase
{
	GENERATED_USTRUCT_BODY()

public:
	UPROPERTY(EditAnywhere)
	FName LevelName;
};