#pragma once
#include "GameLoadingScreenManager.generated.h"

UCLASS()
class GAMEPLAY_API UGameLoadingScreenManager : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
};
