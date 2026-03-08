#include "GlobalStateMachineSubsystem.h"

#include "GameplayGlobalStateMachineSettings.h"
#include "GlobalStateMachineTable.h"
#include "GameFramework/GameplayMessageSubsystem.h"

DEFINE_LOG_CATEGORY(LogStateMachine);

void UGlobalStateMachineSubsystem::OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame)
{
	if (MsgPreSaveGame.SaveGameObject)
	{
		auto& StateMachineSave = MsgPreSaveGame.SaveGameObject->StateMachineSave;
		for (auto& GlobalStateMachineKV : GlobalStateMachines)
		{
			GlobalStateMachineSaveInfo.FindOrAdd(GlobalStateMachineKV.Key,
				FStateMachineSaveInfo{
					.StateMachineActiveStates = GlobalStateMachineKV.Value->GetAllActiveStateGuidsCopy()
				});
		}
		StateMachineSave.GlobalStateMachineInfos.StateMachineInfos = GlobalStateMachineSaveInfo;
	}
}

void UGlobalStateMachineSubsystem::OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame)
{
	if (MsgPostLoadGame.SaveGameObject)
	{
		auto& StateMachineSave = MsgPostLoadGame.SaveGameObject->StateMachineSave;
		GlobalStateMachineSaveInfo = StateMachineSave.GlobalStateMachineInfos.StateMachineInfos;
		LoadAllGlobalStateMachines();
	}
}

void UGlobalStateMachineSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Super::Initialize(Collection);
	
	InitializeAllGlobalStateMachines();
	
	GameplayMessageSubsystem = &UGameplayMessageSubsystem::Get(this);
	GameplayMessageSubsystem->RegisterListener(MSG_PreSaveGame, this, &ThisClass::OnPreSaveGame);
	GameplayMessageSubsystem->RegisterListener(MSG_PostLoadGame, this, &ThisClass::OnPostLoadGame);
}

void UGlobalStateMachineSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

UGlobalStateMachineSubsystem& UGlobalStateMachineSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UGlobalStateMachineSubsystem* StateMachineSubsystem = UGameInstance::GetSubsystem<UGlobalStateMachineSubsystem>(World->GetGameInstance());
	check(StateMachineSubsystem);
	return *StateMachineSubsystem;
}

void UGlobalStateMachineSubsystem::StartEventStateMachine(FGameplayTag Tag)
{
	if (USMInstance* StateMachine = EventStateMachines.FindRef(Tag); StateMachine && !StateMachine->HasStarted())
	{
		StateMachine->Start();
	}
}

void UGlobalStateMachineSubsystem::InitializeAllGlobalStateMachines()
{
	const UGameplayGlobalStateMachineSettings* GlobalStateMachineSettings = GetDefault<UGameplayGlobalStateMachineSettings>();
	const FString GlobalStateMachineConfigTablePath = GlobalStateMachineSettings->GlobalStateMachineConfigTable.ToString();
	if (const UDataTable* GlobalStateMachineConfigTable = LoadObject<UDataTable>(nullptr, *GlobalStateMachineConfigTablePath, nullptr, LOAD_None, nullptr))
	{
		static const FString ContextString(TEXT("UGlobalStateMachineSubsystem::InitializeAllGlobalStateMachines"));
		TArray<FGlobalStateMachineConfigRow*> GlobalStateMachineConfigRow;
		GlobalStateMachineConfigTable->GetAllRows(ContextString, GlobalStateMachineConfigRow);
	
		for (int index = 0; index < GlobalStateMachineConfigRow.Num(); ++index)
		{
			auto& Row = *GlobalStateMachineConfigRow[index];
			if (!GlobalStateMachines.Contains(Row.StateMachineTag))
			{
				USMInstance* StateInstance = NewObject<USMInstance>(this, Row.StateMachine, NAME_None, RF_NoFlags);
				GlobalStateMachines.Add(Row.StateMachineTag, StateInstance);
				InitializeStateMachine(Row.StateMachineTag, true);
			}
			else
				UE_LOG(LogStateMachine, Error, TEXT("UGlobalStateMachineSubsystem: Repeat global state machine tag '%s' is found."), *Row.StateMachineTag.ToString())
		}
	}
	const FString EventStateMachineConfigTablePath = GlobalStateMachineSettings->EventStateMachineConfigTable.ToString();
	if (const UDataTable* EventStateMachineConfigTable = LoadObject<UDataTable>(nullptr, *EventStateMachineConfigTablePath, nullptr, LOAD_None, nullptr))
	{
		static const FString ContextString(TEXT("UGlobalStateMachineSubsystem::InitializeAllEventStateMachines"));
		TArray<FGlobalStateMachineConfigRow*> EventStateMachineConfigRow;
		EventStateMachineConfigTable->GetAllRows(ContextString, EventStateMachineConfigRow);
	
		for (int index = 0; index < EventStateMachineConfigRow.Num(); ++index)
		{
			auto& Row = *EventStateMachineConfigRow[index];
			if (!EventStateMachines.Contains(Row.StateMachineTag))
			{
				USMInstance* StateInstance = NewObject<USMInstance>(this, Row.StateMachine, NAME_None, RF_NoFlags);
				EventStateMachines.Add(Row.StateMachineTag, StateInstance);
				InitializeStateMachine(Row.StateMachineTag, false);
			}
			else
				UE_LOG(LogStateMachine, Error, TEXT("UGlobalStateMachineSubsystem: Repeat global state machine tag '%s' is found."), *Row.StateMachineTag.ToString())
		}
	}
}

bool UGlobalStateMachineSubsystem::TryLoadStateMachineArchive(FGameplayTag StateMachineTag)
{
	if (USMInstance* StateMachine = GlobalStateMachines.FindRef(StateMachineTag))
	{
		if (GlobalStateMachineSaveInfo.Contains(StateMachineTag))
		{
			if (!StateMachine->IsInitialized())
				StateMachine->Initialize(this);
			StateMachine->LoadFromMultipleStates(GlobalStateMachineSaveInfo[StateMachineTag].StateMachineActiveStates);
			StateMachine->Start();
			return true;
		}
	}
	return false;
}

void UGlobalStateMachineSubsystem::InitializeStateMachine(FGameplayTag StateMachineTag, bool ShouldStart)
{
	// 先尝试读档，如果没有读档成功再自动初始化
	if (!TryLoadStateMachineArchive(StateMachineTag))
	{
		if (USMInstance* StateMachine = GlobalStateMachines.FindRef(StateMachineTag))
		{
			StateMachine->Initialize(this);
			if (ShouldStart)
				StateMachine->Start();
		}
		if (USMInstance* StateMachine = EventStateMachines.FindRef(StateMachineTag))
		{
			StateMachine->Initialize(this);
			if (ShouldStart)
				StateMachine->Start();
		}
	}
}

void UGlobalStateMachineSubsystem::ShutdownStateMachine(FGameplayTag StateMachineTag)
{
	if (USMInstance* StateMachine = GlobalStateMachines.FindRef(StateMachineTag))
	{
		StateMachine->Shutdown();
	}
}

void UGlobalStateMachineSubsystem::ReinitializeStateMachine(FGameplayTag StateMachineTag, bool ShouldStart)
{
	ShutdownStateMachine(StateMachineTag);
	InitializeStateMachine(StateMachineTag, ShouldStart);
}

void UGlobalStateMachineSubsystem::LoadAllGlobalStateMachines()
{
	TArray<FGameplayTag> StateMachineTags;
	GlobalStateMachines.GetKeys(StateMachineTags);
	for (const auto& StateMachineTag : StateMachineTags)
	{
		ReinitializeStateMachine(StateMachineTag, true);
	}
}
