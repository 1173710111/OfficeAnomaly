#pragma once
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/SaveGame/SaveGameMessage.h"

#include "StateMachineSubsystem.generated.h"

UCLASS()
class UStateMachineSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	TMap<FGuid, FActorStateMachineSaveInfo> StateMachineActorInfos;
	
	UPROPERTY()
	UGameplayMessageSubsystem* GameplayMessageSubsystem;
	
	void OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame);
	void OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame);
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
	static UStateMachineSubsystem& Get(const UObject* WorldContextObject);

	void SaveStateMachine(FGuid SMActorGuid, FGuid SMCompGuid, const TArray<FGuid>& SMActiveStates);
	bool TryLoadStateMachine(FGuid SMActorGuid, FGuid SMCompGuid, TArray<FGuid>& SMActiveStates) const;
};