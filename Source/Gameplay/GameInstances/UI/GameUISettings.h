#pragma once

#include "Engine/DeveloperSettingsBackedByCVars.h"
#include "GameUISettings.generated.h"

class UObject;

USTRUCT()
struct FUIMainProgressConfig
{
	GENERATED_BODY()
	
	UPROPERTY(config, EditAnywhere, meta = (AllowedClasses="/Script/Engine.SoundBase"))
	FSoftObjectPath MainProgressSoundEffect;
};

UCLASS(config=Game, defaultconfig, meta=(DisplayName="Game UI Settings"))
class UGameUISettings : public UDeveloperSettingsBackedByCVars
{
	GENERATED_BODY()

public:
	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath GameMainMenuWidget;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath GamePauseMenuWidget;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath MainProgressWidget;
	
	UPROPERTY(config, EditAnywhere)
	FUIMainProgressConfig MainProgressConfig;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath TaskGuideWidget;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath HealthBarWidget;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath BossHealthBarWidget;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath SettingsWidget;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath FileWidget;

	UPROPERTY(config, EditAnywhere, meta = (MetaClass="/Script/UMG.UserWidget"))
	FSoftClassPath FrontPointWidget;
};

