#pragma once

#include "GameplayTagContainer.h"
#include "SMInstance.h"
#include "SMGameplayInstance.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnObservedProgressStageUpdatedSignature, const struct FGameplayTag&, ProgressTag, const struct FGameplayTag&, NewHighestObservedStageTag);

UCLASS(Blueprintable, BlueprintType)
class USMGameplayInstance : public USMInstance
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "State Machine Instance|Gameplay|Progress")
	TArray<FGameplayTag> ObservedProgressStageTag;
private:
	TMap<FGameplayTag, TArray<FGameplayTag>> ObservedProgressStageMap;
	TMap<FGameplayTag, FGameplayTag> CurrentProgressStageMap;
	
	UPROPERTY(BlueprintAssignable, Category = "Logic Driver|State Machine Instances|Gameplay|Progress")
	FOnObservedProgressStageUpdatedSignature OnObservedProgressStageUpdatedEvent;

public:
	virtual void Initialize(UObject* Context) override;
	virtual void Start() override;
	virtual void Stop() override;
	
	void OnProgressStageUpdated(FGameplayTag ProgressTag, const FGameplayTag& ProgressStageTag);

protected:
	UFUNCTION(BlueprintCallable)
	void RegisterObservedProgressStageTags(const TArray<FGameplayTag>& ProgressStageTags);
};