#pragma once

#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "GameplayLevelSettings.generated.h"

class UObject;

UCLASS(config=Game, defaultconfig, meta=(DisplayName="GameplayLevelSettings"))
class UGameplayLevelSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath LevelConfigTable;

	UPROPERTY(Config, EditAnywhere)
	FName MainMenuLevelIdentifier;

	UPROPERTY(Config, EditAnywhere)
	FName GameplayStartLevelIdentifier;
};
