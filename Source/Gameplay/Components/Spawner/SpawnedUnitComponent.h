#pragma once

#include "SpawnedUnitComponent.generated.h"

DECLARE_MULTICAST_DELEGATE(FOnSpawnerUnitDead);

UCLASS()
class USpawnedUnitComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	FOnSpawnerUnitDead OnSpawnerUnitDead;
};