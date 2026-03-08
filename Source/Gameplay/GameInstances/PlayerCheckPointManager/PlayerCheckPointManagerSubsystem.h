#pragma once

#include "GameplayTagContainer.h"
#include "PlayerCheckPointTable.h"
#include "GameInstances/SaveGame/SaveGameMessage.h"
#include "Global/GlobalMessageEvents.h"
#include "PlayerCheckPointManagerSubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogCheckPoint, Log, All);

UCLASS()
class UPlayerCheckPointManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	TArray<FPlayerCheckPointConfigRow> PlayerCheckPointConfigs;
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable)
	void ResetPlayerToCheckPoint();
	
private:
	void OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld);
};