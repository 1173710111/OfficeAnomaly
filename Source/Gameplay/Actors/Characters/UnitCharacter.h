#pragma once

#include "UnitCharacterBase.h"
#include "Components/Battle/BattleComponent.h"
#include "Interfaces/BattleInterface.h"
#include "UnitCharacter.generated.h"

/*
 * 单位Character
 */
UCLASS()
class AUnitCharacter : public AUnitCharacterBase, public IBattleInterface
{
	GENERATED_UCLASS_BODY()

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite)
	UBattleComponent* BattleComponent;
};
