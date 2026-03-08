// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayActor.h"
#include "Actors/Area/AreaBase.h"
#include "GameFramework/Actor.h"
#include "NoteActor.generated.h"

UCLASS()
class GAMEPLAY_API ANoteActor : public AAreaBase
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ANoteActor();

	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Basic")
	FString NoteTitle;
	UPROPERTY(BlueprintReadWrite, EditAnywhere, Category = "Basic")
	FString NoteText;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
};
