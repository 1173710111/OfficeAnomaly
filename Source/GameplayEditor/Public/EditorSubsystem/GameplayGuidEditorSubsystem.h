#pragma once

#include "GameplayGuidEditorSubsystem.generated.h"

UCLASS()
class UGameplayGuidEditorSubsystem : public UEditorSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
    
private:
	bool bIsDuplicatingActor = false;
	void OnPasteActorBegin();
	void OnPasteActorEnd();
	void OnDuplicateActorsBegin();
	void OnDuplicateActorsEnd();
	void EnsureGameplayGuid(AActor* Object) const;
	void OnActorAdded(AActor* InActor) const;
};