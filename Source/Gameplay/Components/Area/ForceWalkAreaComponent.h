#pragma once
#include "AreaComponentBase.h"
#include "ForceWalkAreaComponent.generated.h"

UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName = "Force Walk Component"))
class UForceWalkAreaComponent : public UAreaComponentBase
{
	GENERATED_UCLASS_BODY()

protected:
	virtual void OnAreaBeginOverlap(UShapeComponent* FinalComponent, AActor* OtherActor) override;
	virtual void OnAreaEndOverlap(UShapeComponent* FinalComponent, AActor* OtherActor) override;
};