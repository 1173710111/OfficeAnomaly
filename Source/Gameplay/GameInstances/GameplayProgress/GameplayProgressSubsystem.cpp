#include "GameplayProgressSubsystem.h"
#include "GameplayTagsManager.h"
#include "GameplayProgressTagSettings.h"

void UGameplayProgressSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Super::Initialize(Collection);

	GameplayMessageSubsystem = &UGameplayMessageSubsystem::Get(this);

	const FString ProgressTagStageTablePath = GetDefault<UGameplayProgressTagSettings>()->GameplayProgressStageTagDataTable.ToString();
	if (const UDataTable* ProgressTagStageTable = LoadObject<UDataTable>(nullptr, *ProgressTagStageTablePath, nullptr, LOAD_None, nullptr))
	{
		static const FString ContextString(TEXT("UGameplayProgressManager::PopulateProgressStageTagFromDataTable"));
		TArray<FGameplayTagTableRow*> ProgressStageTagRows;
		ProgressTagStageTable->GetAllRows(ContextString, ProgressStageTagRows);
	
		for (int index = 0; index < ProgressStageTagRows.Num(); ++index)
		{
			ProgressTagValueMap.FindOrAdd(FGameplayTag::RequestGameplayTag(ProgressStageTagRows[index]->Tag), index);
		}
	}

	GameplayMessageSubsystem->RegisterListener(MSG_PreSaveGame, this, &ThisClass::OnPreSaveGame);
	GameplayMessageSubsystem->RegisterListener(MSG_PostLoadGame, this, &ThisClass::OnPostLoadGame);
}

void UGameplayProgressSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

UGameplayProgressSubsystem& UGameplayProgressSubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UGameplayProgressSubsystem* ProgressSubsystem = UGameInstance::GetSubsystem<UGameplayProgressSubsystem>(World->GetGameInstance());
	check(ProgressSubsystem);
	return *ProgressSubsystem;
}

void UGameplayProgressSubsystem::EnsureProgressStages(const TArray<FGameplayTag>& ProgressStageTags)
{
	for (auto& ProgressStageTag : ProgressStageTags)
		EnsureProgressStage(ProgressStageTag);
}

void UGameplayProgressSubsystem::EnsureProgressStage(const FGameplayTag ProgressStageTag)
{
	if (!ProgressStageTag.IsValid())
		return;
	
	if (const int* NewStageIdPtr = ProgressTagValueMap.Find(ProgressStageTag))
	{
		if (const FGameplayTag ProgressTag = ProgressStageTag.RequestDirectParent(); ProgressTag.IsValid())
		{
			bool bProgressPushed = false;
			if (const FGameplayTag* CurrentStageTagPtr = ProgressStageMap.Find(ProgressTag))
			{
				// 当前已存在 Progress，检查 Stage 是否要推进
				if (ProgressTagValueMap[*CurrentStageTagPtr] < *NewStageIdPtr)
				{
					ProgressStageMap[ProgressTag] = ProgressStageTag;
					bProgressPushed = true;
				}
			}
			else
			{
				// 当前未开启该 Progress，直接设置 ProgressStage
				ProgressStageMap.Add(ProgressTag, ProgressStageTag);
				bProgressPushed = true;
			}
			
			if (bProgressPushed)
			{
				GameplayMessageSubsystem->BroadcastMessage(ProgressTag, ProgressStageTag);
			}
		}
	}
}

bool UGameplayProgressSubsystem::IsStageReached(const FGameplayTag ProgressStageTag) const
{
	if (!ProgressStageTag.IsValid())
		return false;
	
	if (const int* NewStageIdPtr = ProgressTagValueMap.Find(ProgressStageTag))
	{
		if (const FGameplayTag ProgressTag = ProgressStageTag.RequestDirectParent(); ProgressTag.IsValid())
		{
			if (const FGameplayTag* CurrentStageTagPtr = ProgressStageMap.Find(ProgressTag))
			{
				return *NewStageIdPtr <= ProgressTagValueMap[*CurrentStageTagPtr];
			}
		}
	}
	return false;
}

bool UGameplayProgressSubsystem::GetHighestReachedStage(const TArray<FGameplayTag>& ProgressStageTags, FGameplayTag& HighestReachedStageTag) const
{
	constexpr int ProgressTagNotFound = -2;
	constexpr int ProgressTagFound = -1;
	
	if (ProgressStageTags.IsEmpty())
		return false;
	
	FGameplayTag ProgressTag;
	const FGameplayTag* HighestReachedStageTagPtr = nullptr;
	int HighestStageValue = ProgressTagNotFound;
	int CurrentStageValue = ProgressTagNotFound;
	for (auto& StageTag : ProgressStageTags)
	{
		// 获取 StageValue，判断 StageTag 是否是一个 ProgressStage
		if (const int* IterStageValuePtr = ProgressTagValueMap.Find(StageTag))
		{
			const int IterStageValue = *IterStageValuePtr;
			
			// 还未获取到 ProgressTag 时，需要尝试获取 ProgressTag
			if (HighestStageValue == ProgressTagNotFound)
			{
				if (ProgressTag = StageTag.RequestDirectParent(); ProgressTag.IsValid())
				{
					HighestStageValue = ProgressTagFound;
					if (const FGameplayTag* CurrentStageTagPtr = ProgressStageMap.Find(ProgressTag))
						CurrentStageValue = ProgressTagValueMap[*CurrentStageTagPtr];
					if (IterStageValue <= CurrentStageValue)
					{
						HighestReachedStageTagPtr = &StageTag;
						HighestStageValue = IterStageValue;
					}
				}
			}
			else
			{
				// 获取到 ProgressTag 后，检查 StageValue 是否更大
				if (const FGameplayTag ParentTag = StageTag.RequestDirectParent(); ParentTag == ProgressTag)
				{
					if (IterStageValue <= CurrentStageValue && IterStageValue > HighestStageValue)
					{
						HighestReachedStageTagPtr = &StageTag;
						HighestStageValue = IterStageValue;
					}
				}
			}
		}
	}

	if (HighestReachedStageTagPtr)
		HighestReachedStageTag = *HighestReachedStageTagPtr;

	return HighestReachedStageTagPtr != nullptr;
}

void UGameplayProgressSubsystem::OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame)
{
	auto& GameplayProgressSave = MsgPreSaveGame.SaveGameObject->GameplayProgressSave;
	ProgressStageMap.GenerateValueArray(GameplayProgressSave.ProgressStageArray);
}

void UGameplayProgressSubsystem::OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame)
{
	auto& GameplayProgressSave = MsgPostLoadGame.SaveGameObject->GameplayProgressSave;
	ProgressStageMap.Reset();
	for (auto& ProgressStageTag: GameplayProgressSave.ProgressStageArray)
	{
		if (FGameplayTag ProgressTag = ProgressStageTag.RequestDirectParent(); ProgressTag.IsValid())
		{
			ProgressStageMap.Add(ProgressTag, ProgressStageTag);
		}
	}
}

bool UGameplayProgressSubsystem::CheckGameplayProgressCondition(const FGameplayProgressCondition& GameplayProgressCondition) const
{
	if (GameplayProgressCondition.LogicMode == EGameplayProgressConditionLogicMode::And)
	{
		for (auto& CheckReachStage : GameplayProgressCondition.CheckStagesReached)
		{
			if (!IsStageReached(CheckReachStage))
				return false;
		}
		for (auto& CheckNotReachStage : GameplayProgressCondition.CheckStagesNotReached)
		{
			if (IsStageReached(CheckNotReachStage))
				return false;
		}
		return true;
	}
	else
	{
		for (auto& CheckReachStage : GameplayProgressCondition.CheckStagesReached)
		{
			if (IsStageReached(CheckReachStage))
				return true;
		}
		for (auto& CheckNotReachStage : GameplayProgressCondition.CheckStagesNotReached)
		{
			if (!IsStageReached(CheckNotReachStage))
				return true;
		}
		return false;
	}
}

bool UGameplayProgressSubsystem::CheckGameplayProgressCompositeCondition(
	const FGameplayProgressCompositeCondition& GameplayProgressCompositeCondition) const
{
	if (GameplayProgressCompositeCondition.LogicMode == EGameplayProgressConditionLogicMode::And)
	{
		for (auto& Condition : GameplayProgressCompositeCondition.Conditions)
			if (!CheckGameplayProgressCondition(Condition))
				return false;
		return true;
	}
	else
	{
		for (auto& Condition : GameplayProgressCompositeCondition.Conditions)
			if (CheckGameplayProgressCondition(Condition))
				return true;
		return false;
	}
}
