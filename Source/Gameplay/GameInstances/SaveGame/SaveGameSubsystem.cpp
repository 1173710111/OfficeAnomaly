#include "SaveGameSubsystem.h"

#include "AutoSaveProgressStageRow.h"
#include "AutoSaveProgressStageSettings.h"
#include "SaveGameObject.h"
#include "NativeGameplayTags.h"
#include "SaveGameMessage.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"
#include "GameInstances/UI/GameUISubsystem.h"
#include "Global/GlobalMessageEvents.h"
#include "Kismet/GameplayStatics.h"

void USaveGameSubsystem::OnProgressStageUpdated(FGameplayTag ProgressTag, const FGameplayTag& ProgressStageTag)
{
	if (AutoSaveProgressStages.Contains(ProgressStageTag))
		AutoSave();
}

void USaveGameSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Super::Initialize(Collection);

	auto& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	GameplayMessageSubsystem.RegisterListener(
		MSG_RequestSaveGame,
		this,
		&ThisClass:: OnRequestSaveGame);
	GameplayMessageSubsystem.RegisterListener(
		MSG_RequestLoadGame,
		this,
		&ThisClass::OnRequestLoadGame);

	auto* AutoSaveSettings = GetDefault<UAutoSaveSettings>();
	const FString AutoSaveProgressStageDataTablePath = AutoSaveSettings->AutoSaveProgressStageDataTable.ToString();
	if (const UDataTable* AutoSaveProgressStageDataTable = LoadObject<UDataTable>(nullptr, *AutoSaveProgressStageDataTablePath, nullptr, LOAD_None, nullptr))
	{
		const FString ContextString(TEXT("USaveGameSubsystem::GetAutoSaveConfigTable"));
		for (const TArray<FName> RowNames = AutoSaveProgressStageDataTable->GetRowNames(); const FName RowName : RowNames)
		{
			if (const auto* ConfigRow = AutoSaveProgressStageDataTable->FindRow<FAutoSaveProgressStageRow>(RowName, ContextString))
			{
				AutoSaveProgressStages.Add(ConfigRow->TriggerAutoSaveProgressStage);
				AutoSaveProgress.Add(ConfigRow->TriggerAutoSaveProgressStage.RequestDirectParent());
			}
		}
	}
	for (const FGameplayTag Progress : AutoSaveProgress)
	{
		GameplayMessageSubsystem.RegisterListener(Progress, this, &ThisClass::OnProgressStageUpdated);
	}
}

void USaveGameSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void USaveGameSubsystem::OnRequestSaveGame(FGameplayTag channel, const FMsgRequestSaveGame& param)
{
	SaveGame(param);
}

void USaveGameSubsystem::OnRequestLoadGame(FGameplayTag channel, const FMsgRequestLoadGame& param)
{
	LoadGame(param);
}

TArray<FString> USaveGameSubsystem::OnRequestQueryGameList(FGameplayTag channel, const FMsgRequestQueryGameList& param)
{
	return QueryGameList();
}

void USaveGameSubsystem::OnRequestDeleteGame(FGameplayTag channel, const FMsgRequestDeleteGame& param)
{
	DeleteGame(param);
}


void USaveGameSubsystem::SaveGame(const FMsgRequestSaveGame& param)
{
	if (USaveGameObject* SaveGameInstance = Cast<USaveGameObject>(
		UGameplayStatics::CreateSaveGameObject((USaveGameObject::StaticClass()))))
	{
		CurrentSaveSlotName = param.SlotName;
		SaveGameInstance->SaveSlotName = param.SlotName;
		// 获取当前时间
		FDateTime Now = FDateTime::Now();
		// 转成字符串（格式：YYYY-MM-DD HH:MM:SS）
		FString TimeString = Now.ToString(TEXT("%Y-%m-%d %H:%M:%S"));
		SaveGameInstance->SaveSlotTime = TimeString;
		
		// 广播需要存档的事件
		FMsgPreSaveGame PreSaveGameParam;
		PreSaveGameParam.SaveGameObject = SaveGameInstance;
		auto& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
		GameplayMessageSubsystem.BroadcastMessage(MSG_BeforeSaveGame, FMsgBeforeSaveGame());
		GameplayMessageSubsystem.BroadcastMessage(MSG_PreSaveGame, PreSaveGameParam);
		
		// 把存档信息存储到硬盘上
		// 更新当前时间
		Now = FDateTime::Now();
		TimeString = Now.ToString(TEXT("%Y-%m-%d %H:%M:%S"));
		SaveGameInstance->SaveSlotTime = TimeString;
		if (UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveGameInstance->SaveSlotName, 0))
		{
			UE_LOG(LogTemp, Log, TEXT("Game saved successfully! Slot: %s"), *SaveGameInstance -> SaveSlotName);
		}
	}
}

bool USaveGameSubsystem::LoadGame(const FMsgRequestLoadGame& param)
{
	if (!UGameplayStatics::DoesSaveGameExist(param.SlotName, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Game name %s is not existed."), *param.SlotName);
	}
	else if (USaveGameObject* LoadedGame = Cast<USaveGameObject>(
		UGameplayStatics::LoadGameFromSlot(param.SlotName, 0)))
	{
		UE_LOG(LogTemp, Warning, TEXT("Game Loaded successfully! Slot: %s"), *LoadedGame -> SaveSlotName);
		CurrentSaveSlotName = param.SlotName;
		auto& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
		GameplayMessageSubsystem.BroadcastMessage(MSG_PostLoadGame, FMsgPostLoadGame{.SaveGameObject = LoadedGame});
		GameplayMessageSubsystem.BroadcastMessage(MSG_ResetWorld, FMsgResetWorld{.WorldResetType = EWorldResetType::LoadArchive});
		//关闭主菜单
		UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::MainMenu, false);
		return true;
	}
	return false;
}

FString USaveGameSubsystem::CreateNewGameSaveSlot()
{
	// 假设 QuerySaves() 返回所有现有存档的名称
	TArray<FString> ExistingSaves = QueryGameList();

	int32 MaxIndex = 0;

	// 遍历已有的存档名，找出最大的编号
	for (const FString& SaveName : ExistingSaves)
	{
		int32 Index = 0;

		// 匹配 "Game_" 开头的名字
		if (SaveName.StartsWith(TEXT("Game_")))
		{
			FString IndexStr = SaveName.Mid(5); // 提取数字部分
			if (IndexStr.IsNumeric())
			{
				Index = FCString::Atoi(*IndexStr);
				MaxIndex = FMath::Max(MaxIndex, Index);
			}
		}
	}
	
	// 新的存档编号 +1
	int32 NewIndex = MaxIndex + 1;

	// 返回新的存档名
	return FString::Printf(TEXT("Game_%d"), NewIndex);
}

FString USaveGameSubsystem::CreateNewGameSave(FName StartLevelIdentifier)
{
	FString NewGameSlotName = CreateNewGameSaveSlot();
	if (USaveGameObject* SaveGameInstance = Cast<USaveGameObject>(
	UGameplayStatics::CreateSaveGameObject((USaveGameObject::StaticClass()))))
	{
		SaveGameInstance->SaveSlotName = NewGameSlotName;
		SaveGameInstance->LevelInfo.LevelIdentifier = StartLevelIdentifier;
		// 获取当前时间
		FDateTime Now = FDateTime::Now();
		FString TimeString = Now.ToString(TEXT("%Y-%m-%d %H:%M:%S"));
		SaveGameInstance->SaveSlotTime = TimeString;
		
		// 把存档信息存储到硬盘上
		if (UGameplayStatics::SaveGameToSlot(SaveGameInstance, SaveGameInstance->SaveSlotName, 0))
		{
			UE_LOG(LogTemp, Log, TEXT("New game save created successfully! Slot: %s"), *SaveGameInstance -> SaveSlotName);
		}
	}

	return NewGameSlotName;
}

TArray<FString> USaveGameSubsystem::QueryGameList()
{
	TArray<FString> SlotNames;
	FString SaveDir = FPaths::ProjectSavedDir() / TEXT("SaveGames");
	UE_LOG(LogTemp, Log, TEXT("Project saved directory: %s"), *SaveDir);
	TArray<FString> SlotFiles;
	IFileManager::Get().FindFiles(SlotFiles, *(SaveDir / TEXT("*.sav")), true, false);
	for (const FString& File : SlotFiles)
	{
		FString SlotName = FPaths::GetBaseFilename(File);
		if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
		{
			SlotNames.Add(SlotName);
		}
	}
	return SlotNames;
}

TArray<USaveGameObject*> USaveGameSubsystem::QueryGameObjectListBySlotTime()
{
	TArray<USaveGameObject*> SlotObjects;
	FString SaveDir = FPaths::ProjectSavedDir() / TEXT("SaveGames");
	UE_LOG(LogTemp, Log, TEXT("Project saved directory: %s"), *SaveDir);
	TArray<FString> SlotFiles;
	IFileManager::Get().FindFiles(SlotFiles, *(SaveDir / TEXT("*.sav")), true, false);
	for (const FString& File : SlotFiles)
	{
		FString SlotName = FPaths::GetBaseFilename(File);
		if (UGameplayStatics::DoesSaveGameExist(SlotName, 0))
		{
			SlotObjects.Add(this->GetSaveGameObject(SlotName));
		}
	}
	SlotObjects.Sort([](const USaveGameObject& A, const USaveGameObject& B)
	{
		return A.SaveSlotTime > B.SaveSlotTime;
	});
	return SlotObjects;
}


void USaveGameSubsystem::DeleteGame(const FMsgRequestDeleteGame& param)
{
	if (UGameplayStatics::DoesSaveGameExist(param.SlotName, 0))
	{
		const bool bDeleteSuccessfully = UGameplayStatics::DeleteGameInSlot(param.SlotName, 0);
		UE_LOG(LogTemp, Log, TEXT("Delete game by slotname - %s - successfully: %s"), *param.SlotName, bDeleteSuccessfully?TEXT("Yes"): TEXT("No"));
	}
	else
	{
		UE_LOG(LogTemp, Warning, TEXT("Game name %s is not existed."), *param.SlotName);
	}
}

USaveGameObject* USaveGameSubsystem::GetSaveGameObject(const FString SlotName)
{
	if (!UGameplayStatics::DoesSaveGameExist(SlotName, 0))
	{
		UE_LOG(LogTemp, Warning, TEXT("Game name %s is not existed."), *SlotName);
		return nullptr;
	}
	if (USaveGameObject* LoadedGame = Cast<USaveGameObject>(
		UGameplayStatics::LoadGameFromSlot(SlotName, 0)))
	{
		return LoadedGame;
	}else
	{
		return nullptr;
	}
}

void USaveGameSubsystem::ReloadGame(EWorldResetType WorldResetType)
{
	if (!CurrentSaveSlotName.IsEmpty())
		LoadGame(FMsgRequestLoadGame{.SlotName = CurrentSaveSlotName});
	else
		UGameplayMessageSubsystem::Get(this).BroadcastMessage(MSG_ResetWorld, FMsgResetWorld{.WorldResetType = WorldResetType});
}

void USaveGameSubsystem::AutoSave()
{
	if (!CurrentSaveSlotName.IsEmpty())
		SaveGame(FMsgRequestSaveGame{.SlotName = CurrentSaveSlotName});
	else
	{
		FString NewGameSlotName = CreateNewGameSaveSlot();
		SaveGame(FMsgRequestSaveGame{.SlotName = NewGameSlotName});
	}
}

USaveGameSubsystem& USaveGameSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	USaveGameSubsystem* SaveGameSubsystem = UGameInstance::GetSubsystem<USaveGameSubsystem>(World->GetGameInstance());
	check(SaveGameSubsystem);
	return *SaveGameSubsystem;
}
