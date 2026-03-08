#include "ProgressEventSubsystem.h"
#include "ProgressEventSettings.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/UI/GameUISubsystem.h"
#include "Global/GlobalMessageEvents.h"

void UProgressEventSubsystem::InitializeObservingProgressEvents()
{
	if (const UProgressEventSettings* ProgressEventSettings = GetDefault<UProgressEventSettings>())
	{
		const FString MainProgressEventConfigTablePath = ProgressEventSettings->UIMainProgressEventConfigTable.ToString();
		if (const UDataTable* MainProgressEventConfigTable = LoadObject<UDataTable>(nullptr, *MainProgressEventConfigTablePath, nullptr, LOAD_None, nullptr))
		{
			static const FString ContextString(TEXT("UProgressEventSubsystem::PopulateMainProgressEventConfigFromDataTable"));
			TArray<FUIMainProgressEventConfigRow*> MainProgressEventConfigRows;
			MainProgressEventConfigTable->GetAllRows(ContextString, MainProgressEventConfigRows);
			for (int index = 0; index < MainProgressEventConfigRows.Num(); ++index)
			{
				if (MainProgressEventConfigRows[index] && MainProgressEventConfigRows[index]->TriggerProgressStage.IsValid())
				{
					auto& ConfigRow = *MainProgressEventConfigRows[index];
					ObservingMainProgressEvents.FindOrAdd(ConfigRow.TriggerProgressStage) = ConfigRow;
					ObservingProgressStageGroups.FindOrAdd(ConfigRow.TriggerProgressStage.RequestDirectParent());
				}
			}
		}
		const FString TaskGuideEventConfigTablePath = ProgressEventSettings->UITaskGuideEventConfigTable.ToString();
		if (const UDataTable* TaskGuideEventConfigTable = LoadObject<UDataTable>(nullptr, *TaskGuideEventConfigTablePath, nullptr, LOAD_None, nullptr))
		{
			static const FString ContextString(TEXT("UProgressEventSubsystem::PopulateTaskGuideEventConfigFromDataTable"));
			TArray<FUITaskGuideEventConfigRow*> TaskGuideEventConfigRows;
			TaskGuideEventConfigTable->GetAllRows(ContextString, TaskGuideEventConfigRows);
			for (int index = 0; index < TaskGuideEventConfigRows.Num(); ++index)
			{
				if (TaskGuideEventConfigRows[index] && TaskGuideEventConfigRows[index]->TriggerProgressStage.IsValid())
				{
					auto& ConfigRow = *TaskGuideEventConfigRows[index];
					ObservingTaskGuideEvents.Add(ConfigRow);
					ObservingProgressStageGroups.FindOrAdd(ConfigRow.TriggerProgressStage.RequestDirectParent())
						.ObservingProgressStages.FindOrAdd(EProgressEventType::TaskGuideEvent)
						.AddUnique(ConfigRow.TriggerProgressStage);
				}
			}
		}
	}
}

void UProgressEventSubsystem::RegisterMessages()
{
	auto& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	for (const auto& ProgressTag : ObservingProgressStageGroups)
	{
		GameplayMessageSubsystem.RegisterListener(ProgressTag.Key, this, &ThisClass::OnProgressStageUpdated);
	}
	GameplayMessageSubsystem.RegisterListener(MSG_ResetWorld, this, &ThisClass::OnResetWorld);
}

// 这里假定线性推进，暂不处理存在支线任务的情况
void UProgressEventSubsystem::UpdateTaskGuideUI()
{
	for (int i = ObservingTaskGuideEvents.Num() - 1; i >= 0; --i)
	{
		auto& TaskGuideEvent = ObservingTaskGuideEvents[i];
		if (GameplayProgressSubsystem->IsStageReached(TaskGuideEvent.TriggerProgressStage))
		{
			GameUISubsystem->UpdateGuidUIText(TaskGuideEvent.TaskGuideText);
			return;
		}
	}
	GameUISubsystem->UpdateGuidUIText(FString());
}

void UProgressEventSubsystem::OnProgressStageUpdated(FGameplayTag ProgressTag, const FGameplayTag& ProgressStageTag)
{
	if (const auto* MainProgressEvent = ObservingMainProgressEvents.Find(ProgressStageTag))
	{
		if (!MainProgressEvent->EventText.IsEmpty())
			GameUISubsystem->ShowMainProgressUI(MainProgressEvent->EventText, MainProgressEvent->EventTextShowTime);
	}
	UpdateTaskGuideUI();
}

void UProgressEventSubsystem::OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld)
{
	UpdateTaskGuideUI();
}

void UProgressEventSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Collection.InitializeDependency<UGameUISubsystem>();
	Collection.InitializeDependency<UGameplayProgressSubsystem>();
	Super::Initialize(Collection);

	GameUISubsystem = &UGameUISubsystem::Get(this);
	GameplayProgressSubsystem = &UGameplayProgressSubsystem::Get(this);

	InitializeObservingProgressEvents();
	RegisterMessages();
}

void UProgressEventSubsystem::Deinitialize()
{
	Super::Deinitialize();
}
