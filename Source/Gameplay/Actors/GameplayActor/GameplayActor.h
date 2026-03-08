#pragma once
#include "Interfaces/GameplayGuidInterface.h"

#include "GameplayActor.generated.h"

UCLASS(Blueprintable)
class AGameplayActor : public AActor, public IGameplayGuidInterface
{
	GENERATED_BODY()

private:
	UPROPERTY(VisibleAnywhere, Category=GameplayGuid)
	FGuid Guid;

public:
	virtual void GenerateGuid() override;
	virtual FGuid GetGuid() const override;
};