#include "GameplayProgressAreaComponent.h"

#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"

UGameplayProgressAreaComponent::UGameplayProgressAreaComponent(FObjectInitializer const & ObjectInitializer)
{
	bShouldBindAreaOverlap = 1;
}

void UGameplayProgressAreaComponent::OnAreaBeginOverlap(UShapeComponent* FirstComponent, AActor* OtherActor)
{
	UGameplayProgressSubsystem::Get(this).EnsureProgressStages(GameplayProgressStageConfig);
}
