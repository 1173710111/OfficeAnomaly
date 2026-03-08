#include "GameplayAudioComponent.h"

#include "Kismet/GameplayStatics.h"

UGameplayAudioComponent::UGameplayAudioComponent(const FObjectInitializer& ObjectInitializer): Sound(nullptr), NeedLoop(false),
                                                                               LoopTimer(1),
                                                                               bIsInitEnabled(true),
                                                                               VolumeMultiplier(1), PitchMultiplier(1),
                                                                               bHasInitialized(false),
                                                                               bIsEnabled(false), Timer(0)
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

void UGameplayAudioComponent::SetEnabled(bool Enabled)
{
	if (bHasInitialized && bIsEnabled == Enabled)
		return;
	
	bIsEnabled = Enabled;
	if (bIsEnabled)
	{
		Timer = LoopTimer;
		UGameplayStatics::PlaySoundAtLocation(this, Sound, GetOwner()->GetActorLocation(), GetOwner()->GetActorRotation(), VolumeMultiplier, PitchMultiplier);
	}
}

void UGameplayAudioComponent::BeginPlay()
{
	Super::BeginPlay();

	if (!bHasInitialized)
	{
		SetEnabled(bIsInitEnabled);
	}
}

void UGameplayAudioComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	bHasInitialized = false;
	Super::EndPlay(EndPlayReason);
}

void UGameplayAudioComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (!NeedLoop || !bIsEnabled)
		return;

	Timer -= DeltaTime;
	if (Timer < 0)
	{
		Timer = LoopTimer;
		UGameplayStatics::PlaySoundAtLocation(this, Sound, GetOwner()->GetActorLocation(), GetOwner()->GetActorRotation(), VolumeMultiplier, PitchMultiplier);
	}
}
