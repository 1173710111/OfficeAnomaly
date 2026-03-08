#pragma once

#include "SMInstance.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameInstances/StateMachine/StateMachineSubsystem.h"
#include "Global/GlobalMessageEvents.h"

#include "GameplayStateMachineComponent.generated.h"

UCLASS(Blueprintable, meta=(BlueprintSpawnableComponent, DisplayName = "Gameplay State Machine Component"))
class UGameplayStateMachineComponent : public UActorComponent
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY(EditAnywhere, Category = "State Machine Components")
	FGuid Guid;
	
	/**
	 * Automatically initialize the state machine when the component begins play. This will set the Context to the owning actor of this component.
	 * This happens in two stages: On InitializeComponent the state machine is instantiated, on BeginPlay the state machine is initialized.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State Machine Components", meta = (ExposeOnSpawn = true))
	uint8 bInitializeOnBeginPlay: 1;
	
	/** Automatically start the state machine when the component begins play. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State Machine Components", meta = (EditCondition = "bInitializeOnBeginPlay", ExposeOnSpawn = true))
	uint8 bStartOnBeginPlay: 1;
	
	UPROPERTY(EditAnywhere, Instanced, Category = StateMachine)
	USMInstance* StateMachine;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "State Machine Components", meta = (ExposeOnSpawn = true))
	uint8 bNeedSaveArchive: 1;

	virtual void OnComponentCreated() override;
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	virtual void TickComponent(float DeltaTime, ELevelTick TickType,
	                           FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable)
	void Initialize();
	UFUNCTION(BlueprintCallable)
	void Shutdown();
	UFUNCTION(BlueprintCallable)
	void Reinitialize();
	UFUNCTION(BlueprintCallable)
	void Start();
	UFUNCTION(BlueprintCallable)
	void Stop();
	UFUNCTION(BlueprintCallable)
	void Restart();


private:
	UPROPERTY(Transient)
	UStateMachineSubsystem* StateMachineSubsystem;

	FGuid GetOwnerGameplayGuid() const;
	bool CanSaveArchive() const;
	void TrySaveArchive() const;
	bool TryLoadArchive();

	void BindGameplayMessageEvents();
	void UnbindGameplayMessageEvents();
	void OnBeforeSaveGame(FGameplayTag Channel, const FMsgBeforeSaveGame& MsgBeforeSaveGame);
	void OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld);
};