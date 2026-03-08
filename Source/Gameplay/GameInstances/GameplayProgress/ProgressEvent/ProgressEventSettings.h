#pragma once

#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "ProgressEventSettings.generated.h"

UCLASS(config=Game, defaultconfig, meta=(DisplayName="Progress Event Settings"))
class UProgressEventSettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath UIMainProgressEventConfigTable;
	
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses = "/Script/Engine.DataTable"))
	FSoftObjectPath UITaskGuideEventConfigTable;
};

