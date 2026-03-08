// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "UISchedulingSubSystem.generated.h"

/**
 * 
 */
UCLASS()
class GAMEPLAY_API UUISchedulingSubSystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

public:
	virtual void Tick(float DeltaTime) override;
	virtual  TStatId GetStatId() const override;
private:
	void IsLookingAtNoteActor();
};
