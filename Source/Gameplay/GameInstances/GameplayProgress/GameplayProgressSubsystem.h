#pragma once
#include "GameplayProgressConditionTypes.h"
#include "GameplayTagContainer.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/SaveGame/SaveGameMessage.h"
#include "GameplayProgressSubsystem.generated.h"

struct FMsgPostLoadGame;
UCLASS(BlueprintType)
class GAMEPLAY_API UGameplayProgressSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	TMap<FGameplayTag, int> ProgressTagValueMap;
	TSet<FGameplayTag> ActivatedProgressTags;
	TMap<FGameplayTag, FGameplayTag> ProgressStageMap;

	UPROPERTY()
	UGameplayMessageSubsystem* GameplayMessageSubsystem;

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	
	static UGameplayProgressSubsystem& Get(const UObject* WorldContextObject);

	UFUNCTION(BlueprintCallable)
	void EnsureProgressStages(const TArray<FGameplayTag>& ProgressStageTags);
	
	UFUNCTION(BlueprintCallable)
	void EnsureProgressStage(const FGameplayTag ProgressStageTag);

	UFUNCTION(BlueprintCallable)
	bool IsStageReached(const FGameplayTag ProgressStageTag) const;

	UFUNCTION(BlueprintCallable)
	bool GetHighestReachedStage(const TArray<FGameplayTag>& ProgressStageTags, FGameplayTag& HighestReachedStageTag) const;

	void OnPreSaveGame(FGameplayTag Channel, const FMsgPreSaveGame& MsgPreSaveGame);
	void OnPostLoadGame(FGameplayTag Channel, const FMsgPostLoadGame& MsgPostLoadGame);

	bool CheckGameplayProgressCondition(const FGameplayProgressCondition& GameplayProgressCondition) const;
	bool CheckGameplayProgressCompositeCondition(const FGameplayProgressCompositeCondition& GameplayProgressCompositeCondition) const;
};
