#include "GameplayProgressFunctionLibrary.h"
#include "GameplayProgressSubsystem.h"

bool UGameplayProgressFunctionLibrary::IsGameplayProgressStageReached(const UObject* WorldContextObject,
                                                                      FGameplayTag ProgressStageTag)
{
	return UGameplayProgressSubsystem::Get(WorldContextObject).IsStageReached(ProgressStageTag);
}

bool UGameplayProgressFunctionLibrary::CheckGameplayProgressCondition(const UObject* WorldContextObject,
	FGameplayProgressCondition GameplayProgressCondition)
{
	return UGameplayProgressSubsystem::Get(WorldContextObject).CheckGameplayProgressCondition(GameplayProgressCondition);
}

bool UGameplayProgressFunctionLibrary::CheckGameplayProgressCompositeCondition(const UObject* WorldContextObject,
	FGameplayProgressCompositeCondition GameplayProgressCompositeCondition)
{
	return UGameplayProgressSubsystem::Get(WorldContextObject).CheckGameplayProgressCompositeCondition(GameplayProgressCompositeCondition);
}
