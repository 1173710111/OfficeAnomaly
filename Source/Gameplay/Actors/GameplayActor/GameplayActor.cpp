#include "GameplayActor.h"

void AGameplayActor::GenerateGuid()
{
	Guid = GetRandomGuid();
}

FGuid AGameplayActor::GetGuid() const
{
	return Guid;
}
