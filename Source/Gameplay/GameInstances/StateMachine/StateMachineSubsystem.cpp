#include "StateMachineSubsystem.h"
#include "GameFramework/GameplayMessageSubsystem.h"

void UStateMachineSubsystem::OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame)
{
	if (MsgPreSaveGame.SaveGameObject)
	{
		auto& StateMachineSubsystemSave = MsgPreSaveGame.SaveGameObject->StateMachineSave;
		StateMachineSubsystemSave.StateMachineActorInfos = StateMachineActorInfos;
	}
}

void UStateMachineSubsystem::OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame)
{
	StateMachineActorInfos.Reset();
	if (MsgPostLoadGame.SaveGameObject)
	{
		auto& StateMachineSave = MsgPostLoadGame.SaveGameObject->StateMachineSave;
		StateMachineActorInfos = StateMachineSave.StateMachineActorInfos;
	}
}

void UStateMachineSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Super::Initialize(Collection);

	GameplayMessageSubsystem = &UGameplayMessageSubsystem::Get(this);

	GameplayMessageSubsystem->RegisterListener(MSG_PreSaveGame, this, &ThisClass::OnPreSaveGame);
	GameplayMessageSubsystem->RegisterListener(MSG_PostLoadGame, this, &ThisClass::OnPostLoadGame);
}

void UStateMachineSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

UStateMachineSubsystem& UStateMachineSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UStateMachineSubsystem* StateMachineSubsystem = UGameInstance::GetSubsystem<UStateMachineSubsystem>(World->GetGameInstance());
	check(StateMachineSubsystem);
	return *StateMachineSubsystem;
}

void UStateMachineSubsystem::SaveStateMachine(FGuid SMActorGuid, FGuid SMCompGuid, const TArray<FGuid>& SMActiveStates)
{
	StateMachineActorInfos.FindOrAdd(SMActorGuid).StateMachineInfos.FindOrAdd(SMCompGuid).StateMachineActiveStates = SMActiveStates;
}

bool UStateMachineSubsystem::TryLoadStateMachine(FGuid SMActorGuid, FGuid SMCompGuid, TArray<FGuid>& SMActiveStates) const
{
	if (const auto* StateMachineActorInfo = StateMachineActorInfos.Find(SMActorGuid))
	{
		if (const auto* StateMachineState = StateMachineActorInfo->StateMachineInfos.Find(SMCompGuid))
		{
			SMActiveStates = StateMachineState->StateMachineActiveStates;
			return true;
		}
	}
	return false;
}
