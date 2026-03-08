#include "ForceWalkAreaComponent.h"

#include "Components/Battle/BattleComponent.h"

UForceWalkAreaComponent::UForceWalkAreaComponent(FObjectInitializer const & ObjectInitializer)
{
	bShouldBindAreaOverlap = 1;
}

void UForceWalkAreaComponent::OnAreaBeginOverlap(UShapeComponent* FinalComponent, AActor* OtherActor)
{
	if (auto* BattleComponent = OtherActor->GetComponentByClass<UBattleComponent>())
	{
		BattleComponent->SetState(EBattleStateType::CanOnlyWalk, true);
	}
}
void UForceWalkAreaComponent::OnAreaEndOverlap(UShapeComponent* FinalComponent, AActor* OtherActor)
{
	if (auto* BattleComponent = OtherActor->GetComponentByClass<UBattleComponent>())
	{
		BattleComponent->SetState(EBattleStateType::CanOnlyWalk, false);
	}
}