#pragma once

#include "LevelTable.h"
#include "GameInstances/SaveGame/SaveGameMessage.h"
#include "LevelManagerSubsystem.generated.h"

UCLASS()
class ULevelManagerSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FName, FLevelConfigRow> LevelConfig;

	UPROPERTY(Transient)
	FName MainMenuLevelIdentifier;
	UPROPERTY(Transient)
	FName CurrentLevelIdentifier;
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	static ULevelManagerSubsystem& Get(const UObject* WorldContextObject);

	void OpenLevel(FName LevelIdentifier);
	
private:
	void OnPostLoadMapWithWorld(UWorld* World);
	void UpdateCurrentLevelInfo();
	const TTuple<FName, FLevelConfigRow>* GetLevelConfigRow(const UWorld* World) const;
	void OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame);
	void OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame);
};