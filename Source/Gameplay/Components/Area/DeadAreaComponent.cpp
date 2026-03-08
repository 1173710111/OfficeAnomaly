#include "DeadAreaComponent.h"

#include "Components/Battle/BattleComponent.h"

UDeadAreaComponent::UDeadAreaComponent(FObjectInitializer const & ObjectInitializer)
{
	bShouldBindAreaOverlap = 1;
}

void UDeadAreaComponent::OnAreaBeginOverlap(UShapeComponent* FinalComponent, AActor* OtherActor)
{
	if (UBattleComponent* BattleComponent = OtherActor->GetComponentByClass<UBattleComponent>())
	{
		BattleComponent->BeAttacked(FBattleAttackInfo{.Damage = 100000000000.f});
	}
}
