#include "GameplayStateMachineComponent.h"

#include "Actors/GameplayActor/GameplayActor.h"

#if WITH_EDITOR
void EnsureGuid(UGameplayStateMachineComponent* InStateMachineComponent)
{
	if (!InStateMachineComponent || InStateMachineComponent->HasAnyFlags(RF_ClassDefaultObject))
		return;

	if (const UWorld* World = InStateMachineComponent->GetWorld(); !World || (World->WorldType != EWorldType::Editor && World->WorldType != EWorldType::EditorPreview))
		return;
	
	bool NeedGenGuid = false;
	if (!InStateMachineComponent->Guid.IsValid())
	{
		NeedGenGuid = true;
	}
	else if (const auto* Owner = InStateMachineComponent->GetOwner(); IsValid(Owner))
	{
		auto& Components = Owner->GetComponents();
		for (auto& Comp : Components)
		{
			if (const auto* StateMachineComp = Cast<UGameplayStateMachineComponent>(Comp); StateMachineComp && StateMachineComp != InStateMachineComponent && InStateMachineComponent->Guid == StateMachineComp->Guid)
			{
				NeedGenGuid = true;
				break;
			}
		}
	}

	if (NeedGenGuid)
	{
		const FGuid Guid = FGuid::NewGuid();
		if (UGameplayStateMachineComponent* ArchetypeComp = Cast<UGameplayStateMachineComponent>(InStateMachineComponent->GetArchetype());
			ArchetypeComp && !ArchetypeComp->HasAnyFlags(RF_ClassDefaultObject))
		{
			ArchetypeComp->Guid = Guid;
			ArchetypeComp->Modify();
		}
		InStateMachineComponent->Guid = Guid;
		InStateMachineComponent->Modify();
	}
}
#endif

UGameplayStateMachineComponent::UGameplayStateMachineComponent(FObjectInitializer const & ObjectInitializer):
	bInitializeOnBeginPlay(true),
	bStartOnBeginPlay(true),
	StateMachine(nullptr),
	bNeedSaveArchive(false),
	StateMachineSubsystem(nullptr)
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UGameplayStateMachineComponent::OnComponentCreated()
{
	Super::OnComponentCreated();
#if WITH_EDITOR
	EnsureGuid(this);
#endif
}

void UGameplayStateMachineComponent::BeginPlay()
{
	Super::BeginPlay();
	
	BindGameplayMessageEvents();
	StateMachineSubsystem = &UStateMachineSubsystem::Get(this);
	if (StateMachine)
	{
		Initialize();
	}
}

void UGameplayStateMachineComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	TrySaveArchive();
	Shutdown();
	UnbindGameplayMessageEvents();
	Super::EndPlay(EndPlayReason);
}

void UGameplayStateMachineComponent::TickComponent(float DeltaTime, ELevelTick TickType,
                                                   FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
}

void UGameplayStateMachineComponent::Initialize()
{
	// 先尝试读档，如果没有读档成功再自动初始化
	if (!TryLoadArchive())
	{
		if (bInitializeOnBeginPlay)
		{
			StateMachine->Initialize(GetOwner());
			if (bStartOnBeginPlay)
				StateMachine->Start();
		}
	}
}

void UGameplayStateMachineComponent::Shutdown()
{
	if (StateMachine)
	{
		StateMachine->Shutdown();
	}
}

void UGameplayStateMachineComponent::Reinitialize()
{
	Shutdown();
	Initialize();
}

void UGameplayStateMachineComponent::Start()
{
	if (StateMachine)
		StateMachine->Start();
}

void UGameplayStateMachineComponent::Stop()
{
	if (StateMachine)
		StateMachine->Stop();
}

void UGameplayStateMachineComponent::Restart()
{
	if (StateMachine)
	{
		StateMachine->Restart();
	}
}

FGuid UGameplayStateMachineComponent::GetOwnerGameplayGuid() const
{
	if (const IGameplayGuidInterface* GameplayGuidInterface = Cast<IGameplayGuidInterface>(GetOwner()))
	{
		return GameplayGuidInterface->GetGuid();
	}
	return FGuid();
}

bool UGameplayStateMachineComponent::CanSaveArchive() const
{
	return bNeedSaveArchive && GetOwnerGameplayGuid().IsValid();
}

void UGameplayStateMachineComponent::TrySaveArchive() const
{
	if (!StateMachine || !CanSaveArchive())
		return;
	
	StateMachineSubsystem->SaveStateMachine(GetOwnerGameplayGuid(), Guid, StateMachine->GetAllActiveStateGuidsCopy());
}

bool UGameplayStateMachineComponent::TryLoadArchive()
{
	if (!StateMachine || !CanSaveArchive())
		return false;
	
	if (TArray<FGuid> LoadedActiveStateGuids; StateMachineSubsystem->TryLoadStateMachine(GetOwnerGameplayGuid(), Guid, LoadedActiveStateGuids))
	{
		if (!StateMachine->IsInitialized())
			StateMachine->Initialize(GetOwner());
		StateMachine->LoadFromMultipleStates(LoadedActiveStateGuids);
		StateMachine->Start();
		return true;
	}
	return false;
}

void UGameplayStateMachineComponent::BindGameplayMessageEvents()
{
	auto& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	GameplayMessageSubsystem.RegisterListener(MSG_BeforeSaveGame, this, &ThisClass::OnBeforeSaveGame);
	GameplayMessageSubsystem.RegisterListener(MSG_ResetWorld, this, &ThisClass::OnResetWorld);
}

void UGameplayStateMachineComponent::UnbindGameplayMessageEvents()
{
	auto& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	GameplayMessageSubsystem.UnregisterListener(this);
	GameplayMessageSubsystem.UnregisterListener(this);
}

void UGameplayStateMachineComponent::OnBeforeSaveGame(FGameplayTag Channel, const FMsgBeforeSaveGame& MsgBeforeSaveGame)
{
	TrySaveArchive();
}

void UGameplayStateMachineComponent::OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld)
{
	Reinitialize();
}
