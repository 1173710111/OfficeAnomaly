#pragma once
#include "AreaComponentBase.h"
#include "DeadAreaComponent.generated.h"

UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName = "Dead Area Component"))
class UDeadAreaComponent : public UAreaComponentBase
{
	GENERATED_UCLASS_BODY()

protected:
	virtual void OnAreaBeginOverlap(UShapeComponent* FinalComponent, AActor* OtherActor) override;
};