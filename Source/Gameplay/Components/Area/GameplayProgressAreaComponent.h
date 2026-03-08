#pragma once

#include "AreaComponentBase.h"
#include "GameplayTagContainer.h"
#include "Actors/Area/AreaBase.h"
#include "GameplayProgressAreaComponent.generated.h"

UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName = "Level Streaming Area Component"))
class UGameplayProgressAreaComponent : public UAreaComponentBase
{
	GENERATED_UCLASS_BODY()

private:
	UPROPERTY(EditAnywhere)
	TArray<FGameplayTag> GameplayProgressStageConfig;

protected:
	virtual void OnAreaBeginOverlap(UShapeComponent* FirstComponent, AActor* OtherActor) override;
};