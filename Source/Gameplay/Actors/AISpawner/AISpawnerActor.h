#pragma once
#include "Actors/Characters/UnitCharacter.h"
#include "Actors/GameplayActor/GameplayActor.h"
#include "StateMachine/ProgressLogicGate/GSMProgressLogicGateInterface.h"

#include "AISpawnerActor.generated.h"

UCLASS()
class AAISpawnerBase : public AGameplayActor, public IGSMProgressLogicGateInterface
{
	GENERATED_UCLASS_BODY()
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<AUnitCharacter> AIClass;
	UPROPERTY(EditAnywhere)
	float DelayDestroyTimer = 5;
	UPROPERTY(Transient)
	float Timer = -1;
	UPROPERTY(EditAnywhere)
	bool InitEnabled;

	UPROPERTY(Transient)
	AUnitCharacter* SpawnedCharacter;
	UPROPERTY(Transient)
	bool bHasInitialized;
	UPROPERTY(Transient)
	bool bIsEnabled;

	UPROPERTY(EditAnywhere)
	FGameplayTag SpawnedUnitDeadProgressStage;
	
	void SetSpawnerEnabled(bool IsEnabled);
	void SpawnAI();
	void DestroyAI(bool bDestroyImmediately);

	void OnSpawnedUnitDead();
	void OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld);
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
public:
	virtual void OnProgressLogicGateEnabled_Implementation() override;
	virtual void Tick(float DeltaSeconds) override;
	virtual void OnProgressLogicGateDisabled_Implementation() override;
};