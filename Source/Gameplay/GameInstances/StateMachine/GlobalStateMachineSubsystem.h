#pragma once
#include "SMInstance.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/SaveGame/SaveGameMessage.h"

#include "GlobalStateMachineSubsystem.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogStateMachine, Log, All);

UCLASS()
class UGlobalStateMachineSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	UPROPERTY(Transient)
	TMap<FGameplayTag, USMInstance*> GlobalStateMachines;
	UPROPERTY(Transient)
	TMap<FGameplayTag, FStateMachineSaveInfo> GlobalStateMachineSaveInfo;
	UPROPERTY(Transient)
	TMap<FGameplayTag, USMInstance*> EventStateMachines;
	
	UPROPERTY()
	UGameplayMessageSubsystem* GameplayMessageSubsystem;
	
	void OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame);
	void OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame);
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
	static UGlobalStateMachineSubsystem& Get(const UObject* WorldContextObject);

	void StartEventStateMachine(FGameplayTag Tag);
	
private:
	void InitializeAllGlobalStateMachines();
	bool TryLoadStateMachineArchive(FGameplayTag StateMachineTag);
	void InitializeStateMachine(FGameplayTag StateMachineTag, bool ShouldStart);
	void ShutdownStateMachine(FGameplayTag StateMachineTag);
	void ReinitializeStateMachine(FGameplayTag StateMachineTag, bool ShouldStart);
	void LoadAllGlobalStateMachines();
};