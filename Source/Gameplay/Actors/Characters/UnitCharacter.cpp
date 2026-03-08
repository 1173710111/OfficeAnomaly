#include "UnitCharacter.h"

AUnitCharacter::AUnitCharacter(const FObjectInitializer& ObjectInitialize)
: Super(ObjectInitialize)
{
	BattleComponent = CreateDefaultSubobject<UBattleComponent>(TEXT("BattleComponent"));
}