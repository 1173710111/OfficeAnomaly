#pragma once

#include "LevelStreamingSubsystem.generated.h"

struct FLevelStreamingRequest;

UENUM()
enum class ELevelStreamingRequestState : uint8
{
	Unloaded,
	LoadedNotVisible,
	LoadedVisible,
};

struct FLevelStreamingStateInfo
{
	ELevelStreamingRequestState RequestState = ELevelStreamingRequestState::Unloaded;
	bool bShouldBlockStreaming = false;

	static FLevelStreamingStateInfo GetLevelStreamingStateInfoFromRequests(const TArray<FLevelStreamingRequest>& Requests);
};

struct FLevelStreamingDefaultStateInfo
{
	bool bShouldBeLoaded;
	bool bShouldBeVisible;
	uint8 bShouldBlockOnLoad;
	uint8 bShouldBlockOnUnload;
	uint8 bDisableDistanceStreaming;
	
	static FLevelStreamingDefaultStateInfo CacheStreamingLevelState(ULevelStreaming* StreamingLevel);
};

struct FLevelStreamingRequest
{
	FGuid Guid;
	FLevelStreamingStateInfo DesireStateInfo;
};

USTRUCT(BlueprintType)
struct FLevelStreamingRequestConfig
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	ELevelStreamingRequestState RequestState;

	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	bool bShouldBlockStreaming;
	
	UPROPERTY(BlueprintReadWrite, EditAnywhere)
	TArray<FName> LevelNames;
};

UCLASS(BlueprintType)
class ULevelStreamingSubsystem : public UTickableWorldSubsystem
{
	GENERATED_BODY()

	UPROPERTY(Transient)
	TMap<FName, ULevelStreaming*> LevelNameToStreamingMap;
	TMap<FName, FLevelStreamingDefaultStateInfo> LevelDefaultStates;
	TMap<FName, FLevelStreamingStateInfo> LevelFinalStates;
	TMap<FName, TArray<FLevelStreamingRequest>> LevelRequestsMap;
	TMap<FGuid, TArray<FLevelStreamingRequestConfig>> RequesterRequestConfigs;

	bool bShouldFlushLevelStreaming = false;
	bool bShouldBlockWorldLevelStreaming = false;
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;
	virtual void PostInitialize() override;
	virtual bool IsTickable() const override;
	virtual void Tick(float DeltaTime) override;
	virtual TStatId GetStatId() const override;

private:
	void SetLevelStateInternal(ULevelStreaming* StreamingLevel, FLevelStreamingStateInfo Request);
	void SetLevelStateInternal(ULevelStreaming* StreamingLevel, FLevelStreamingDefaultStateInfo DefaultStateInfo);
	void UpdateLevelFinalStates(const TSet<FName>& LevelNames);
	void DoRequestLevelState(FGuid Requester, const TArray<FLevelStreamingRequestConfig>& LevelStreamingRequestConfig, TSet<FName>& AffectedLevelNames);
	void DoCancelLevelStateRequest(FGuid Requester, TSet<FName>& AffectedLevelNames);
	
public:
	UFUNCTION(BlueprintCallable)
	void RequestLevelState(FGuid Requester, const TArray<FLevelStreamingRequestConfig>& LevelStreamingRequestConfig);
	
	UFUNCTION(BlueprintCallable)
	void CancelLevelStateRequest(FGuid Requester);

	UFUNCTION(BlueprintCallable)
	void BlockTillLevelStreamingCompleted();
};
