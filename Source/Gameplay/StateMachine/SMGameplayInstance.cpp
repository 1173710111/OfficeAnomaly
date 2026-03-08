#include "SMGameplayInstance.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"

void USMGameplayInstance::Initialize(UObject* Context)
{
	ObservedProgressStageMap.Reset();
	Super::Initialize(Context);
	RegisterObservedProgressStageTags(ObservedProgressStageTag);
}

void USMGameplayInstance::Start()
{
	Super::Start();

	CurrentProgressStageMap.Reset();
	auto& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	const auto& GameplayProgressSubsystem = UGameplayProgressSubsystem::Get(this);
	FGameplayTag HighestStageResult;
	for (const auto& ProgressStagePair : ObservedProgressStageMap)
	{
		GameplayMessageSubsystem.RegisterListener(ProgressStagePair.Key, this, &ThisClass::OnProgressStageUpdated);
		if (GameplayProgressSubsystem.GetHighestReachedStage(ProgressStagePair.Value, HighestStageResult))
		{
			CurrentProgressStageMap.FindOrAdd(ProgressStagePair.Key) = HighestStageResult;
		}
	}
}

void USMGameplayInstance::Stop()
{
	UGameplayMessageSubsystem::Get(this).UnregisterListener(this);
	Super::Stop();
}

void USMGameplayInstance::OnProgressStageUpdated(FGameplayTag ProgressTag, const FGameplayTag& ProgressStageTag)
{
	const auto& GameplayProgressSubsystem = UGameplayProgressSubsystem::Get(this);
	if (FGameplayTag HighestStageResult; GameplayProgressSubsystem.GetHighestReachedStage(ObservedProgressStageMap[ProgressTag], HighestStageResult))
	{
		if (const FGameplayTag* StagePtr = CurrentProgressStageMap.Find(ProgressTag); StagePtr == nullptr || *StagePtr != HighestStageResult)
		{
			CurrentProgressStageMap.FindOrAdd(ProgressTag) = HighestStageResult;
			OnObservedProgressStageUpdatedEvent.Broadcast(ProgressTag, HighestStageResult);
		}
	}
}

void USMGameplayInstance::RegisterObservedProgressStageTags(const TArray<FGameplayTag>& ProgressStageTags)
{
	for (const auto& ProgressStageTag : ProgressStageTags)
	{
		if (ProgressStageTag.IsValid())
		{
			FGameplayTag ProgressTag = ProgressStageTag.RequestDirectParent();
			auto& StageArray = ObservedProgressStageMap.FindOrAdd(ProgressTag);
			StageArray.AddUnique(ProgressStageTag);
		}
	}
}
