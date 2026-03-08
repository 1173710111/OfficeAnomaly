#include "AISpawnerActor.h"

#include "Components/Spawner/SpawnedUnitComponent.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"

AAISpawnerBase::AAISpawnerBase(const FObjectInitializer& ObjectInitializer): InitEnabled(false),
                                                                             SpawnedCharacter(nullptr),
                                                                             bHasInitialized(false), bIsEnabled(false)
{
	PrimaryActorTick.bCanEverTick = true;
	PrimaryActorTick.bStartWithTickEnabled = true;
}

void AAISpawnerBase::SetSpawnerEnabled(bool IsEnabled)
{
	bHasInitialized = true;
	if (this->bIsEnabled != IsEnabled)
	{
		this->bIsEnabled = IsEnabled;
		if (IsEnabled)
		{
			SpawnAI();
		}
		else
		{
			DestroyAI(false);
		}
	}
}

void AAISpawnerBase::SpawnAI()
{
	if (SpawnedCharacter == nullptr)
	{
		const FVector Location = GetActorLocation();
		const FRotator Rotation = GetActorRotation();
		SpawnedCharacter = Cast<AUnitCharacter>(GetWorld()->SpawnActor(AIClass, &Location, &Rotation));
		if (USpawnedUnitComponent* SpawnedUnitComponent = Cast<USpawnedUnitComponent>(
			SpawnedCharacter->AddComponentByClass(USpawnedUnitComponent::StaticClass(), false, FTransform::Identity, false)))
		{
			SpawnedUnitComponent->OnSpawnerUnitDead.AddUObject(this, &ThisClass::OnSpawnedUnitDead);
		}
	}
}

void AAISpawnerBase::DestroyAI(bool bDestroyImmediately)
{
	if (SpawnedCharacter != nullptr)
	{
		if (bDestroyImmediately || DelayDestroyTimer <= 0)
		{
			SpawnedCharacter->Destroy();
			SpawnedCharacter = nullptr;
		}
		else
		{
			Timer = DelayDestroyTimer;
		}
	}
}

void AAISpawnerBase::OnSpawnedUnitDead()
{
	UGameplayProgressSubsystem::Get(this).EnsureProgressStage(SpawnedUnitDeadProgressStage);
}

void AAISpawnerBase::OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld)
{
	if (this->bIsEnabled)
	{
		DestroyAI(true);
		SpawnAI();
	}
}

void AAISpawnerBase::BeginPlay()
{
	Super::BeginPlay();
	UGameplayMessageSubsystem::Get(this).RegisterListener(MSG_ResetWorld, this, &ThisClass::OnResetWorld);
	if (!bHasInitialized)
	{
		SetSpawnerEnabled(InitEnabled);
	}
}

void AAISpawnerBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	bHasInitialized = false;
	if (bIsEnabled)
	{
		SetSpawnerEnabled(false);
	}
	DestroyAI(true);
	UGameplayMessageSubsystem::Get(this).UnregisterListener(this);
	Super::EndPlay(EndPlayReason);
}

void AAISpawnerBase::OnProgressLogicGateEnabled_Implementation()
{
	SetSpawnerEnabled(true);
}

void AAISpawnerBase::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (Timer >= 0)
	{
		Timer -= DeltaSeconds;
		if (Timer <= 0)
		{
			DestroyAI(true);
			Timer = -1;
		}
	}
}

void AAISpawnerBase::OnProgressLogicGateDisabled_Implementation()
{
	SetSpawnerEnabled(false);
}
