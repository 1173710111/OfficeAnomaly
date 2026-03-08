#pragma once

#include "GameplayAudioComponent.generated.h"

UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName = "Gameplay Audio Component"))
class UGameplayAudioComponent : public UActorComponent
{
	GENERATED_UCLASS_BODY()

	UPROPERTY(EditAnywhere)
	USoundBase* Sound;
	UPROPERTY(EditAnywhere)
	bool NeedLoop;
	UPROPERTY(EditAnywhere)
	float LoopTimer;
	UPROPERTY(EditAnywhere)
	bool bIsInitEnabled;
	UPROPERTY(EditAnywhere)
	float VolumeMultiplier;
	UPROPERTY(EditAnywhere)
	float PitchMultiplier;


	UPROPERTY(Transient)
	bool bHasInitialized;
	UPROPERTY(Transient)
	bool bIsEnabled;
	UPROPERTY(Transient)
	float Timer;
	
public:
	UFUNCTION(BlueprintCallable)
	void SetEnabled(bool Enabled);

	virtual void BeginPlay() override;

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
		FActorComponentTickFunction* ThisTickFunction) override;
};