#pragma once
#include "GameplayProgressConditionTypes.h"
#include "GameplayTagContainer.h"
#include "GameplayProgressFunctionLibrary.generated.h"

UCLASS()
class UGameplayProgressFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
	UFUNCTION(BlueprintPure, Category="GameplayProgress", meta=(WorldContext="WorldContextObject", UnsafeDuringActorConstruction="true"))
	static bool IsGameplayProgressStageReached(const UObject* WorldContextObject, FGameplayTag ProgressStageTag);
	
	UFUNCTION(BlueprintPure, Category="GameplayProgress", meta=(WorldContext="WorldContextObject", UnsafeDuringActorConstruction="true"))
	static bool CheckGameplayProgressCondition(const UObject* WorldContextObject, FGameplayProgressCondition GameplayProgressCondition);
	
	UFUNCTION(BlueprintPure, Category="GameplayProgress", meta=(WorldContext="WorldContextObject", UnsafeDuringActorConstruction="true"))
	static bool CheckGameplayProgressCompositeCondition(const UObject* WorldContextObject, FGameplayProgressCompositeCondition GameplayProgressCompositeCondition);
};