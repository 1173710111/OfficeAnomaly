#include "EditorSubsystem/GameplayGuidEditorSubsystem.h"
#include "Interfaces/GameplayGuidInterface.h"

void UGameplayGuidEditorSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	
	FEditorDelegates::OnEditPasteActorsBegin.AddUObject(this, &UGameplayGuidEditorSubsystem::OnPasteActorBegin);
	FEditorDelegates::OnEditPasteActorsEnd.AddUObject(this, &UGameplayGuidEditorSubsystem::OnPasteActorEnd);
	FEditorDelegates::OnDuplicateActorsBegin.AddUObject(this, &UGameplayGuidEditorSubsystem::OnDuplicateActorsBegin);
	FEditorDelegates::OnDuplicateActorsEnd.AddUObject(this, &UGameplayGuidEditorSubsystem::OnDuplicateActorsEnd);
	GEditor->OnLevelActorAdded().AddUObject(this, &UGameplayGuidEditorSubsystem::OnActorAdded);
}

void UGameplayGuidEditorSubsystem::Deinitialize()
{
	Super::Deinitialize();
	
	FEditorDelegates::OnEditPasteActorsBegin.RemoveAll(this);
	FEditorDelegates::OnEditPasteActorsEnd.RemoveAll(this);
	FEditorDelegates::OnDuplicateActorsBegin.RemoveAll(this);
	FEditorDelegates::OnDuplicateActorsEnd.RemoveAll(this);
	GEditor->OnLevelActorAdded().RemoveAll(this);
}

void UGameplayGuidEditorSubsystem::OnPasteActorBegin()
{
	bIsDuplicatingActor = true;
}

void UGameplayGuidEditorSubsystem::OnPasteActorEnd()
{
	bIsDuplicatingActor = false;
}

void UGameplayGuidEditorSubsystem::OnDuplicateActorsBegin()
{
	bIsDuplicatingActor = true;
}

void UGameplayGuidEditorSubsystem::OnDuplicateActorsEnd()
{
	bIsDuplicatingActor = false;
}

void UGameplayGuidEditorSubsystem::EnsureGameplayGuid(AActor* Actor) const
{
	if (Actor->IsTemplate())
		return;
	
	if (auto* GameplayGuidInterface = Cast<IGameplayGuidInterface>(Actor))
	{
		if (const UWorld* World = Actor->GetWorld())
		{
			if (World->IsEditorWorld())
			{
				const bool ForceGenGuid = bIsDuplicatingActor || !GameplayGuidInterface->GetGuid().IsValid();
				FSoftObjectPath ObjectPath(Actor);
				World->GetTimerManager().SetTimerForNextTick([ObjectPath, ForceGenGuid]()
				{
					UObject* Object = ObjectPath.TryLoad();
					if (auto* GameplayGuidInterface = Cast<IGameplayGuidInterface>(Object))
					{
						if (ForceGenGuid || !GameplayGuidInterface->GetGuid().IsValid())
						{
							UE_LOG(LogTemp, Log, TEXT("New Gameplay Guid Object: %s. Do generate Guid."), *Object->GetName());
							GameplayGuidInterface->GenerateGuid();
							Object->Modify();
						}
					}
				});
			}
		}
	}
}

void UGameplayGuidEditorSubsystem::OnActorAdded(AActor* InActor) const
{
	if (!InActor) return;
	EnsureGameplayGuid(InActor);
}
