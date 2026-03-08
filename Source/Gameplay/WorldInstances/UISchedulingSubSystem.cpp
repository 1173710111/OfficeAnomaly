// Fill out your copyright notice in the Description page of Project Settings.


#include "UISchedulingSubSystem.h"

#include "Actors/GameplayActor/NoteActor.h"
#include "Actors/Area/AreaConfigTypes.h"
#include "GameInstances/UI/GameUISubsystem.h"
#include "Kismet/GameplayStatics.h"

void UUISchedulingSubSystem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	this->IsLookingAtNoteActor();
}

TStatId UUISchedulingSubSystem::GetStatId() const
{
	RETURN_QUICK_DECLARE_CYCLE_STAT(UShallowWaterSubsystem, STATGROUP_Tickables);
}


void UUISchedulingSubSystem::IsLookingAtNoteActor()
{
	if (GetWorld()->IsPaused())
		return;
	
	FVector CameraLocation = FVector::ZeroVector;
	FRotator CameraRotation = FRotator::ZeroRotator;
	
	if (const APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);
		FHitResult HitResult;
		GetWorld()->LineTraceSingleByChannel(HitResult, CameraLocation, CameraLocation+CameraRotation.Vector() * 500.0f, ECollisionChannel::ECC_WorldDynamic);

		UGameUISubsystem* GameUISubsystem = GetWorld()->GetGameInstance()->GetSubsystem<UGameUISubsystem>();
		if (const AActor* HitActor = HitResult.GetActor())
		{
			if (const ANoteActor* NoteActor = Cast<ANoteActor>(HitActor))
			{
				const FString NoteTitle = NoteActor->NoteTitle;
				const FString NoteText = NoteActor->NoteText;

				GameUISubsystem->ShowTextUI(NoteTitle, NoteText);
			}else{
				GameUISubsystem->SetUIEnabled(EGameUIType::File, false);
			}
		}
		else{
			GameUISubsystem->SetUIEnabled(EGameUIType::File, false);
		}
	}
}

