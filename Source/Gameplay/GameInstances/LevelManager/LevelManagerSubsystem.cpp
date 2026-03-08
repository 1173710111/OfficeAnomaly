#include "LevelManagerSubsystem.h"
#include "GameplayLevelSettings.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Global/GlobalMessageEvents.h"
#include "Kismet/GameplayStatics.h"

void ULevelManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Super::Initialize(Collection);

	auto* GameplayLevelSettings = GetDefault<UGameplayLevelSettings>();
	const FString LevelConfigTablePath = GameplayLevelSettings->LevelConfigTable.ToString();
	if (const UDataTable* LevelConfigTable = LoadObject<UDataTable>(nullptr, *LevelConfigTablePath, nullptr, LOAD_None, nullptr))
	{
		const FString ContextString(TEXT("ULevelManagerSubsystem::GetLevelConfigTable"));
		for (const TArray<FName> RowNames = LevelConfigTable->GetRowNames(); const FName RowName : RowNames)
		{
			if (const auto* ConfigRow = LevelConfigTable->FindRow<FLevelConfigRow>(RowName, ContextString))
			{
				LevelConfig.FindOrAdd(RowName) = *ConfigRow;
			}
		}
	}
	MainMenuLevelIdentifier = GameplayLevelSettings->MainMenuLevelIdentifier;

	UGameplayMessageSubsystem& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	GameplayMessageSubsystem.RegisterListener(MSG_PreSaveGame, this, &ThisClass::OnPreSaveGame);
	GameplayMessageSubsystem.RegisterListener(MSG_PostLoadGame, this, &ThisClass::OnPostLoadGame);
	
	FCoreUObjectDelegates::PostLoadMapWithWorld.AddUObject(this, &ThisClass::OnPostLoadMapWithWorld);
	UpdateCurrentLevelInfo();
}

void ULevelManagerSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

ULevelManagerSubsystem& ULevelManagerSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	ULevelManagerSubsystem* LevelManagerSubsystem = UGameInstance::GetSubsystem<ULevelManagerSubsystem>(World->GetGameInstance());
	check(LevelManagerSubsystem);
	return *LevelManagerSubsystem;
}

void ULevelManagerSubsystem::OpenLevel(FName LevelIdentifier)
{
	if (auto* Config = LevelConfig.Find(LevelIdentifier))
	{
		UGameplayStatics::OpenLevel(this, Config->LevelName);
	}
}

void ULevelManagerSubsystem::OnPostLoadMapWithWorld(UWorld* World)
{
	UpdateCurrentLevelInfo();
	// 进入不是 MainMenu 的关卡时，触发重置世界
	if (auto* ConfigRow = GetLevelConfigRow(World); !ConfigRow || ConfigRow->Key != MainMenuLevelIdentifier)
		UGameplayMessageSubsystem::Get(this).BroadcastMessage(MSG_ResetWorld, FMsgResetWorld{.WorldResetType = EWorldResetType::EnterLevel});
}

void ULevelManagerSubsystem::UpdateCurrentLevelInfo()
{
	if (auto* ConfigPair = GetLevelConfigRow(GetWorld()))
	{
		CurrentLevelIdentifier = ConfigPair->Key;
	}
	else
	{
		CurrentLevelIdentifier = FName();
	}
}

const TTuple<FName, FLevelConfigRow>* ULevelManagerSubsystem::GetLevelConfigRow(const UWorld* World) const
{
	if (!World)
		return nullptr;

	const FName LevelName = World->GetFName();
	for (auto& LevelConfigPair : LevelConfig)
	{
		if (LevelConfigPair.Value.LevelName == LevelName)
			return &LevelConfigPair;
	}
	return nullptr;
}

void ULevelManagerSubsystem::OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame)
{
	if (MsgPreSaveGame.SaveGameObject)
	{
		auto& LevelInfoSave = MsgPreSaveGame.SaveGameObject->LevelInfo;
		LevelInfoSave.LevelIdentifier = CurrentLevelIdentifier;
	}
}

void ULevelManagerSubsystem::OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame)
{
	if (MsgPostLoadGame.SaveGameObject)
	{
		auto& LevelInfoSave = MsgPostLoadGame.SaveGameObject->LevelInfo;
		if (LevelInfoSave.LevelIdentifier != CurrentLevelIdentifier)
		{
			if (const auto* LevelInfo = LevelConfig.Find(LevelInfoSave.LevelIdentifier))
			{
				UGameplayStatics::OpenLevel(this, LevelInfo->LevelName);
			}
			else
			{
				UE_LOG(LogLevel, Error, TEXT("ULevelManagerSubsystem: LevelIdentifier %s Not Found. Save is deprecated or corrupted."), *LevelInfoSave.LevelIdentifier.ToString())
			}
		}
	}
}
