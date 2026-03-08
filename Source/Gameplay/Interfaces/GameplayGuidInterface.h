#pragma once

#include "GameplayGuidInterface.generated.h"

/**
 * Actor interface providing a gameplay GUID as identifier for save/load and other persistence-related operations.
 * Only applicable to Actor classes.
 */
UINTERFACE()
class UGameplayGuidInterface : public UInterface
{
	GENERATED_BODY()
};

class IGameplayGuidInterface
{
	GENERATED_BODY()

protected:
	virtual FGuid GetRandomGuid() { return FGuid::NewGuid(); }
	
public:
	virtual void GenerateGuid() = 0;
	virtual FGuid GetGuid() const = 0;
};