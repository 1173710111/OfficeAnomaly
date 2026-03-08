#pragma once
#include "AreaComponentBase.h"
#include "GameplayTagContainer.h"
#include "Actors/Area/AreaBase.h"
#include "TeleportAreaComponent.generated.h"

UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName = "Teleport Area Component"))
class UTeleportAreaComponent : public UAreaComponentBase
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY(EditAnywhere)
	AActor* TeleportTarget;
	UPROPERTY(EditAnywhere)
	FName TeleportTag;
	UPROPERTY(EditAnywhere)
	FGameplayTag TeleportTriggerProgressStageTag;
	
protected:
	virtual void OnAreaEndOverlap(UShapeComponent* FinalComponent, AActor* OtherActor) override;
};