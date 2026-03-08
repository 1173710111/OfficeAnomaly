#include "LevelStreamingSubsystem.h"
#include "Kismet/GameplayStatics.h"

FLevelStreamingStateInfo FLevelStreamingStateInfo::GetLevelStreamingStateInfoFromRequests(const TArray<FLevelStreamingRequest>& Requests)
{
	FLevelStreamingStateInfo Result;
	for (auto& Request : Requests)
	{
		auto& DesireInfo = Request.DesireStateInfo;
		if (DesireInfo.RequestState > Result.RequestState)
			Result.RequestState = DesireInfo.RequestState;
		Result.bShouldBlockStreaming |= DesireInfo.bShouldBlockStreaming;
	}
	return Result;
}

FLevelStreamingDefaultStateInfo FLevelStreamingDefaultStateInfo::CacheStreamingLevelState(ULevelStreaming* StreamingLevel)
{
	check(StreamingLevel);
	if (!StreamingLevel)
		return FLevelStreamingDefaultStateInfo();

	return FLevelStreamingDefaultStateInfo{
		.bShouldBeLoaded = StreamingLevel->ShouldBeLoaded(),
		.bShouldBeVisible = StreamingLevel->ShouldBeVisible(),
		.bShouldBlockOnLoad = StreamingLevel->bShouldBlockOnLoad,
		.bShouldBlockOnUnload = StreamingLevel->bShouldBlockOnUnload,
		.bDisableDistanceStreaming = StreamingLevel->bDisableDistanceStreaming,
	};
}

void ULevelStreamingSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	auto& StreamingLevels = GetWorld()->GetStreamingLevels();
	for (ULevelStreaming* StreamingLevel : StreamingLevels)
	{
		FName LevelName = FPackageName::GetShortFName(StreamingLevel->PackageNameToLoad);
		if (!LevelNameToStreamingMap.Contains(LevelName))
		{
			LevelNameToStreamingMap.Add(LevelName, StreamingLevel);
			LevelDefaultStates.Add(LevelName, FLevelStreamingDefaultStateInfo::CacheStreamingLevelState(StreamingLevel));
		}
		else
			UE_LOG(LogLevelStreaming, Warning, TEXT("ULevelStreamingSubsystem: Found repeated streaming level name: %s"), *LevelName.ToString());
	}
}

void ULevelStreamingSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void ULevelStreamingSubsystem::PostInitialize()
{
	Super::PostInitialize();
}

bool ULevelStreamingSubsystem::IsTickable() const
{
	return bShouldFlushLevelStreaming || bShouldBlockWorldLevelStreaming;
}

void ULevelStreamingSubsystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bShouldFlushLevelStreaming)
	{
		GetWorld()->FlushLevelStreaming();
	}
	if (bShouldBlockWorldLevelStreaming)
	{
		BlockTillLevelStreamingCompleted();
		bShouldBlockWorldLevelStreaming = false;
	}
}

TStatId ULevelStreamingSubsystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(LevelStreamingSubsystem, STATGROUP_Tickables);
}

void ULevelStreamingSubsystem::SetLevelStateInternal(ULevelStreaming* StreamingLevel, FLevelStreamingStateInfo Request)
{
	switch (Request.RequestState)
	{
	case ELevelStreamingRequestState::Unloaded:
		StreamingLevel->SetShouldBeLoaded(false);
		StreamingLevel->SetShouldBeVisible(false);
		break;
		
	case ELevelStreamingRequestState::LoadedNotVisible:
		StreamingLevel->SetShouldBeLoaded(true);
		StreamingLevel->SetShouldBeVisible(false);
		break;
		
	case ELevelStreamingRequestState::LoadedVisible:
		StreamingLevel->SetShouldBeLoaded(true);
		StreamingLevel->SetShouldBeVisible(true);
		break;
	}
	
	StreamingLevel->bDisableDistanceStreaming = true;
	StreamingLevel->bShouldBlockOnLoad = StreamingLevel->bShouldBlockOnUnload = Request.bShouldBlockStreaming;
	if (Request.bShouldBlockStreaming && StreamingLevel->GetAsyncRequestIDs().Num())
	{
		bShouldBlockWorldLevelStreaming = true;
	}
}

void ULevelStreamingSubsystem::SetLevelStateInternal(ULevelStreaming* StreamingLevel, FLevelStreamingDefaultStateInfo DefaultStateInfo)
{
	StreamingLevel->SetShouldBeLoaded(DefaultStateInfo.bShouldBeLoaded);
	StreamingLevel->SetShouldBeVisible(DefaultStateInfo.bShouldBeVisible);
	StreamingLevel->bShouldBlockOnLoad = DefaultStateInfo.bShouldBlockOnLoad;
	StreamingLevel->bShouldBlockOnUnload = DefaultStateInfo.bShouldBlockOnUnload;
	StreamingLevel->bDisableDistanceStreaming = DefaultStateInfo.bDisableDistanceStreaming;

	if (StreamingLevel->GetAsyncRequestIDs().Num() &&
		((DefaultStateInfo.bShouldBeLoaded && DefaultStateInfo.bShouldBlockOnLoad ) || (!DefaultStateInfo.bShouldBeLoaded && DefaultStateInfo.bShouldBlockOnUnload)))
	{
		bShouldBlockWorldLevelStreaming = true;
	}
}

void ULevelStreamingSubsystem::UpdateLevelFinalStates(const TSet<FName>& LevelNames)
{
	for (FName LevelName : LevelNames)
	{
		if (ULevelStreaming* StreamingLevel = LevelNameToStreamingMap.FindRef(LevelName))
		{
			if (const auto* Requests = LevelRequestsMap.Find(LevelName); Requests && !Requests->IsEmpty())
			{
				const FLevelStreamingStateInfo ResultStateInfo = FLevelStreamingStateInfo::GetLevelStreamingStateInfoFromRequests(*Requests);
				SetLevelStateInternal(StreamingLevel, ResultStateInfo);
				LevelFinalStates.FindOrAdd(LevelName) = ResultStateInfo;
			}
			else
			{
				SetLevelStateInternal(StreamingLevel, LevelDefaultStates[LevelName]);
				LevelFinalStates.Remove(LevelName);
			}
			bShouldFlushLevelStreaming = true;
		}
	}
}

void ULevelStreamingSubsystem::DoRequestLevelState(FGuid Requester, const TArray<FLevelStreamingRequestConfig>& LevelStreamingRequestConfig, TSet<FName>& AffectedLevelNames)
{
	RequesterRequestConfigs.FindOrAdd(Requester) = LevelStreamingRequestConfig;
	for (auto& RequestConfig : LevelStreamingRequestConfig)
	{
		for (FName LevelName : RequestConfig.LevelNames)
		{
			if (LevelNameToStreamingMap.Contains(LevelName))
			{
				FLevelStreamingStateInfo LevelStreamingStateInfo
				{
					.RequestState = RequestConfig.RequestState,
					.bShouldBlockStreaming = RequestConfig.bShouldBlockStreaming,
				};
				AffectedLevelNames.Add(LevelName);
				LevelRequestsMap.FindOrAdd(LevelName).Add(FLevelStreamingRequest{ .Guid = Requester, .DesireStateInfo = LevelStreamingStateInfo });
			}
		}
	}
}

void ULevelStreamingSubsystem::DoCancelLevelStateRequest(FGuid Requester, TSet<FName>& AffectedLevelNames)
{
	if (auto* OldConfigsPtr = RequesterRequestConfigs.Find(Requester))
	{
		auto& OldConfigs = *OldConfigsPtr;
		for (auto& Config : OldConfigs)
		{
			for (FName LevelName : Config.LevelNames)
			{
				if (auto* LevelRequestsPtr = LevelRequestsMap.Find(LevelName))
				{
					AffectedLevelNames.Add(LevelName);
					LevelRequestsPtr->RemoveAll([&Requester](const FLevelStreamingRequest& Request) { return Request.Guid == Requester; });
					if (LevelRequestsPtr->IsEmpty())
						LevelRequestsMap.Remove(LevelName);
				}
			}
		}
	}
}

void ULevelStreamingSubsystem::RequestLevelState(FGuid Requester, const TArray<FLevelStreamingRequestConfig>& LevelStreamingRequestConfig)
{
	TSet<FName> AffectedLevelNames;
	DoCancelLevelStateRequest(Requester, AffectedLevelNames);
	DoRequestLevelState(Requester, LevelStreamingRequestConfig, AffectedLevelNames);
	UpdateLevelFinalStates(AffectedLevelNames);
}

void ULevelStreamingSubsystem::CancelLevelStateRequest(FGuid Requester)
{
	TSet<FName> AffectedLevelNames;
	DoCancelLevelStateRequest(Requester, AffectedLevelNames);
	UpdateLevelFinalStates(AffectedLevelNames);
}

void ULevelStreamingSubsystem::BlockTillLevelStreamingCompleted()
{
	GetWorld()->BlockTillLevelStreamingCompleted();
}
