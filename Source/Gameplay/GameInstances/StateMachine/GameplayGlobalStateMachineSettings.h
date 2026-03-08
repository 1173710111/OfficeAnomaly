#pragma once

#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "GameplayGlobalStateMachineSettings.generated.h"

class UObject;

UCLASS(config=Game, defaultconfig, meta=(DisplayName="GameplayGlobalStateMachineSettings"))
class UGameplayGlobalStateMachineSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath GlobalStateMachineConfigTable;
	
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath EventStateMachineConfigTable;
};
