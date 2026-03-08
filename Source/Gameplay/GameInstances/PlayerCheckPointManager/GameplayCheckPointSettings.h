#pragma once

#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "GameplayCheckPointSettings.generated.h"

class UObject;

UCLASS(config=Game, defaultconfig, meta=(DisplayName="GameplayCheckPointSettings"))
class UGameplayCheckPointSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath PlayerCheckPointConfigTable;
};
