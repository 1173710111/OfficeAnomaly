#include "TeleportAreaComponent.h"
#include "Components/ShapeComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"
#include "Kismet/GameplayStatics.h"

UTeleportAreaComponent::UTeleportAreaComponent(FObjectInitializer const & ObjectInitializer): TeleportTarget(nullptr)
{
	bShouldBindAreaOverlap = 1;
}

void UTeleportAreaComponent::OnAreaEndOverlap(UShapeComponent* FinalComponent, AActor* OtherActor)
{
	if (TeleportTag.IsNone() || FinalComponent->ComponentHasTag(FName(TeleportTag)))
	{
		const FTransform RelativeTransform = Owner->GetActorTransform().GetRelativeTransform(OtherActor->GetActorTransform());
		if (TeleportTarget)
		{
			FRotator ControllerRelativeRotator;
			if (auto* Character = Cast<ACharacter>(OtherActor))
			{
				if (auto* PC = Cast<APlayerController>(Character->GetController()))
				{
					const FRotator OwnerRotation = Owner->GetActorRotation();
					ControllerRelativeRotator = OwnerRotation - PC->GetControlRotation();
				}
			}
			
			FTransform TargetTransform = RelativeTransform.Inverse() * TeleportTarget->GetActorTransform();
			OtherActor->SetActorTransform(TargetTransform, false, nullptr, ETeleportType::TeleportPhysics);
			if (auto* Character = Cast<ACharacter>(OtherActor))
			{
				Character->FaceRotation(TeleportTarget->GetActorRotation() - ControllerRelativeRotator);
				if (auto* PC = Cast<APlayerController>(Character->GetController()))
				{
					PC->SetControlRotation(TeleportTarget->GetActorRotation() - ControllerRelativeRotator);
				}
			}
			
			if (TeleportTriggerProgressStageTag.IsValid())
			{
				UGameplayProgressSubsystem::Get(this).EnsureProgressStage(TeleportTriggerProgressStageTag);
			}
		}
	}
}
