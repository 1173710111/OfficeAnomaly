#pragma once

#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "GameplayProgressTagSettings.generated.h"

class UObject;

UCLASS(config=Game, defaultconfig, meta=(DisplayName="GameplayProgressTagSettings"))
class UGameplayProgressTagSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath GameplayProgressStageTagDataTable;
};
