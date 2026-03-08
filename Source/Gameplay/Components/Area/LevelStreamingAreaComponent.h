#pragma once
#include "AreaComponentBase.h"
#include "Actors/Area/AreaBase.h"
#include "WorldInstances/LevelStreaming/LevelStreamingSubsystem.h"
#include "LevelStreamingAreaComponent.generated.h"


USTRUCT(BlueprintType)
struct FLevelStreamingAreaConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	ELevelStreamingRequestState RequestState;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FName> LevelNames;

	FLevelStreamingRequestConfig ToRequestConfig(bool bShouldBlockStreaming);
};

UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName = "Level Streaming Area Component"))
class ULevelStreamingAreaComponent : public UAreaComponentBase
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY(EditAnywhere)
	TArray<FLevelStreamingAreaConfig> LevelStreamingRequestConfig;
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

private:
	bool bIsRequested = false;
	void UpdateLevelStreamingStateRequest();
	void DoRequest();
	void CancelRequest();

protected:
	virtual void OnSetAreaEnabled() override;
	virtual void OnSetAreaDisabled() override;
	virtual void OnInnerAreaBeginOverlap(AActor* OtherActor) override;
	virtual void OnInnerAreaEndOverlap(AActor* OtherActor) override;
	virtual void OnOuterAreaBeginOverlap(AActor* OtherActor) override;
	virtual void OnOuterAreaEndOverlap(AActor* OtherActor) override;
};