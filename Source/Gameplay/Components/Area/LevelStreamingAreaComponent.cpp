#include "LevelStreamingAreaComponent.h"

FLevelStreamingRequestConfig FLevelStreamingAreaConfig::ToRequestConfig(bool bShouldBlockStreaming)
{
	return FLevelStreamingRequestConfig{
		.RequestState = RequestState,
		.bShouldBlockStreaming = bShouldBlockStreaming,
		.LevelNames = LevelNames,
	};
}

ULevelStreamingAreaComponent::ULevelStreamingAreaComponent(FObjectInitializer const & ObjectInitializer)
{
	bShouldBindAreaEnabled = bShouldBindInnerAreaOverlap = bShouldBindOuterAreaOverlap = 1;
}

void ULevelStreamingAreaComponent::BeginPlay()
{
	Super::BeginPlay();

	if (Owner)
	{
		UpdateLevelStreamingStateRequest();
	}
}

void ULevelStreamingAreaComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	
	if (Owner)
	{
		CancelRequest();
	}
}

void ULevelStreamingAreaComponent::UpdateLevelStreamingStateRequest()
{
	if (Owner)
	{
		const bool bShouldRequest = Owner->GetInnerAreaOverlappedActors().Num() + Owner->GetOuterAreaOverlappedActors().Num() > 0;
		if (bShouldRequest != bIsRequested || Owner->GetInnerAreaOverlappedActors().Num() > 0)
		{
			if (bShouldRequest)
				DoRequest();
			else
				CancelRequest();
		}
	}
}

void ULevelStreamingAreaComponent::DoRequest()
{
	auto* LevelStreamingSubsystem = GetWorld()->GetSubsystem<ULevelStreamingSubsystem>();
	if (!LevelStreamingSubsystem)
		return;
	
	bIsRequested = true;

	const bool bShouldBlockStreaming = Owner->GetInnerAreaOverlappedActors().Num() > 0;
	TArray<FLevelStreamingRequestConfig> Requests;
	for (auto& Config : LevelStreamingRequestConfig)
	{
		Requests.Add(Config.ToRequestConfig(bShouldBlockStreaming));
	}
	LevelStreamingSubsystem->RequestLevelState(Owner->GetGuid(), Requests);
}

void ULevelStreamingAreaComponent::CancelRequest()
{
	auto* LevelStreamingSubsystem = GetWorld()->GetSubsystem<ULevelStreamingSubsystem>();
	if (!LevelStreamingSubsystem)
		return;
	
	bIsRequested = false;
	LevelStreamingSubsystem->CancelLevelStateRequest(Owner->GetGuid());
}

void ULevelStreamingAreaComponent::OnSetAreaEnabled()
{
	UpdateLevelStreamingStateRequest();
}

void ULevelStreamingAreaComponent::OnSetAreaDisabled()
{
	CancelRequest();
}

void ULevelStreamingAreaComponent::OnInnerAreaBeginOverlap(AActor* OtherActor)
{
	UpdateLevelStreamingStateRequest();
}

void ULevelStreamingAreaComponent::OnInnerAreaEndOverlap(AActor* OtherActor)
{
	UpdateLevelStreamingStateRequest();
}

void ULevelStreamingAreaComponent::OnOuterAreaBeginOverlap(AActor* OtherActor)
{
	UpdateLevelStreamingStateRequest();
}

void ULevelStreamingAreaComponent::OnOuterAreaEndOverlap(AActor* OtherActor)
{
	UpdateLevelStreamingStateRequest();
}
