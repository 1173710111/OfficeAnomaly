#pragma once

#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "AutoSaveProgressStageSettings.generated.h"

class UObject;

UCLASS(config=Game, defaultconfig, meta=(DisplayName="AutoSaveSettings"))
class UAutoSaveSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath AutoSaveProgressStageDataTable;
};
