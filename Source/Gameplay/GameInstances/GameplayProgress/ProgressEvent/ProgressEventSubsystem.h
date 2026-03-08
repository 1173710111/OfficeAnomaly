#pragma once

#include "GameplayTagContainer.h"
#include "UIMainProgressEventTable.h"
#include "UITaskGuideEventTable.h"
#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"
#include "GameInstances/UI/GameUISubsystem.h"
#include "Global/GlobalMessageEvents.h"
#include "ProgressEventSubsystem.generated.h"

enum class EProgressEventType
{
	MainProgressEvent,
	TaskGuideEvent,
};

struct FObservingProgressStageGroups
{
	TMap<EProgressEventType, TArray<FGameplayTag>> ObservingProgressStages;
};

UCLASS()
class UProgressEventSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	UPROPERTY(Transient)
	UGameUISubsystem* GameUISubsystem;
	UPROPERTY(Transient)
	UGameplayProgressSubsystem* GameplayProgressSubsystem;
	
	UPROPERTY(Transient)
	TArray<FGameplayTag> ObservedProgressStageTag;
	
	UPROPERTY(Transient)
	TMap<FGameplayTag, FUIMainProgressEventConfigRow> ObservingMainProgressEvents;
	
	UPROPERTY(Transient)
	TArray<FUITaskGuideEventConfigRow> ObservingTaskGuideEvents;

	TMap<FGameplayTag, FObservingProgressStageGroups> ObservingProgressStageGroups;

private:
	void InitializeObservingProgressEvents();
	void RegisterMessages();
	void UpdateTaskGuideUI();
	void OnProgressStageUpdated(FGameplayTag ProgressTag, const FGameplayTag& ProgressStageTag);
	void OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld);

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
};