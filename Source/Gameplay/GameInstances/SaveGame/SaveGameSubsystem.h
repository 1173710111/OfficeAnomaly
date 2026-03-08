#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "SaveGameMessage.h"
#include "Global/GlobalMessageEvents.h"
#include "Subsystems/WorldSubsystem.h"
#include "SaveGameSubsystem.generated.h"


UCLASS()
class GAMEPLAY_API USaveGameSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	FString CurrentSaveSlotName;

	UPROPERTY(Transient)
	TSet<FGameplayTag> AutoSaveProgressStages;

	UPROPERTY(Transient)
	TSet<FGameplayTag> AutoSaveProgress;
	
	void OnProgressStageUpdated(FGameplayTag ProgressTag, const FGameplayTag& ProgressStageTag);
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
	void OnRequestSaveGame(FGameplayTag channel, const FMsgRequestSaveGame& param);
	void OnRequestLoadGame(FGameplayTag channel, const FMsgRequestLoadGame& param);
	TArray<FString> OnRequestQueryGameList(FGameplayTag channel, const FMsgRequestQueryGameList& param);
	void OnRequestDeleteGame(FGameplayTag channel, const FMsgRequestDeleteGame& param);
	
	UFUNCTION(BlueprintCallable)
	void SaveGame(const FMsgRequestSaveGame& param);
	UFUNCTION(BlueprintCallable)
	bool LoadGame(const FMsgRequestLoadGame& param);
	FString CreateNewGameSaveSlot();
	FString CreateNewGameSave(FName StartLevelIdentifier);
	UFUNCTION(BlueprintCallable)
	TArray<FString> QueryGameList();
	UFUNCTION(BlueprintCallable)
	TArray<USaveGameObject*> QueryGameObjectListBySlotTime();
	UFUNCTION(BlueprintCallable)
	void DeleteGame(const FMsgRequestDeleteGame& param);
	UFUNCTION(BlueprintCallable)
	USaveGameObject* GetSaveGameObject(const FString SlotName);

	UFUNCTION(BlueprintCallable)
	void ReloadGame(EWorldResetType WorldResetType = EWorldResetType::None);
	UFUNCTION(BlueprintCallable)
	void AutoSave();

	static USaveGameSubsystem& Get(const UObject* WorldContextObject);
};
