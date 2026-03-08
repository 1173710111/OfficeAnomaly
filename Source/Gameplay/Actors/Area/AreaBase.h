#pragma once

#include "AreaConfigTypes.h"
#include "Actors/GameplayActor/GameplayActor.h"
#include "StateMachine/ProgressLogicGate/GSMProgressLogicGateInterface.h"
#include "AreaBase.generated.h"

class AAreaBase;

DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE(FOnSetAreaEnabledSignature, AAreaBase, Delegate_OnSetAreaEnabled);
DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE(FOnSetAreaDisabledSignature, AAreaBase, Delegate_OnSetAreaDisabled);
DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_TwoParams(FOnAreaBeginOverlapSignature, AAreaBase, Delegate_OnAreaBeginOverlap, UShapeComponent*, FirstComponent, AActor*, OtherActor);
DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_TwoParams(FOnAreaEndOverlapSignature, AAreaBase, Delegate_OnAreaEndOverlap, UShapeComponent*, FinalComponent, AActor*, OtherActor);
DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FOnInnerAreaBeginOverlapSignature, AAreaBase, Delegate_OnInnerAreaBeginOverlap, AActor*, OtherActor);
DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FOnInnerAreaEndOverlapSignature, AAreaBase, Delegate_OnInnerAreaEndOverlap, AActor*, OtherActor);
DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FOnOuterAreaBeginOverlapSignature, AAreaBase, Delegate_OnOuterAreaBeginOverlap, AActor*, OtherActor);
DECLARE_DYNAMIC_MULTICAST_SPARSE_DELEGATE_OneParam(FOnOuterAreaEndOverlapSignature, AAreaBase, Delegate_OnOuterAreaEndOverlap, AActor*, OtherActor);

USTRUCT()
struct FShapeOverlappedActorsInfo
{
	GENERATED_BODY()

	UPROPERTY()
	TSet<AActor*> OverlappedActor;

	FShapeOverlappedActorsInfo() = default;
	FShapeOverlappedActorsInfo(TSet<AActor*> Actors) : OverlappedActor(Actors){}
};

UCLASS()
class AAreaBase : public AGameplayActor, public IGSMProgressLogicGateInterface
{
	GENERATED_UCLASS_BODY()

public:
	UPROPERTY(EditAnywhere)
	EAreaDetectObjectType DetectObjectType = EAreaDetectObjectType::Player;
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	uint8 bAutoEnabledOnBeginPlay: 1;
	UPROPERTY(EditAnywhere)
	FName InnerShapeTag = FName("AreaInnerShape");
	UPROPERTY(EditAnywhere)
	FName OuterShapeTag = FName("AreaOuterShape");

private:
	UPROPERTY(Transient)
	bool bIsAreaInit;
	UPROPERTY(Transient)
	bool bIsAreaEnabled;
public:
	UFUNCTION(BlueprintCallable)
	void SetAreaEnabled(bool bIsEnabled);
	UFUNCTION(BlueprintPure)
	bool GetAreaEnabled() const { return bIsAreaEnabled; }

private:
	struct FAreaShapeFlag
	{
		typedef uint8 Flags;
		enum Enum
		{
			None = 0,
			InnerShape = 1<<0,
			OuterShape = 1<<1, 
			All = InnerShape | OuterShape,
		};
	};
	TMap<UShapeComponent*, FAreaShapeFlag::Flags> OverlapShapeFlags;
	
	void SetAreaEnabledImpl();
	void SetAreaDisabledImpl();
	
	UPROPERTY(Transient)
	TSet<AActor*> AreaOverlappedActors;
	UPROPERTY(Transient)
	TMap<AActor*, int> AreaOverlappedActorCounts;
	UPROPERTY(Transient)
	TSet<AActor*> InnerAreaOverlappedActors;
	UPROPERTY(Transient)
	TSet<AActor*> OuterAreaOverlappedActors;
	UPROPERTY(Transient)
	TMap<UShapeComponent*, FShapeOverlappedActorsInfo> ShapeOverlappedActors;
public:
	UFUNCTION(BlueprintPure)
	const TSet<AActor*>& GetAreaOverlappedActors() { return AreaOverlappedActors; }
	UFUNCTION(BlueprintPure)
	const TSet<AActor*>& GetInnerAreaOverlappedActors() { return InnerAreaOverlappedActors; }
	UFUNCTION(BlueprintPure)
	const TSet<AActor*>& GetOuterAreaOverlappedActors() { return OuterAreaOverlappedActors; }
private:
	bool IsOtherActorDetective(AActor* OtherActor) const;
	UFUNCTION()
	void OnShapeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
	UFUNCTION()
	void OnShapeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);
public:
	UPROPERTY(BlueprintAssignable)
	FOnSetAreaEnabledSignature Delegate_OnSetAreaEnabled;
	UPROPERTY(BlueprintAssignable)
	FOnSetAreaDisabledSignature Delegate_OnSetAreaDisabled;
	UPROPERTY(BlueprintAssignable)
	FOnAreaBeginOverlapSignature Delegate_OnAreaBeginOverlap;
	UPROPERTY(BlueprintAssignable)
	FOnAreaEndOverlapSignature Delegate_OnAreaEndOverlap;
	UPROPERTY(BlueprintAssignable)
	FOnInnerAreaBeginOverlapSignature Delegate_OnInnerAreaBeginOverlap;
	UPROPERTY(BlueprintAssignable)
	FOnInnerAreaEndOverlapSignature Delegate_OnInnerAreaEndOverlap;
	UPROPERTY(BlueprintAssignable)
	FOnOuterAreaBeginOverlapSignature Delegate_OnOuterAreaBeginOverlap;
	UPROPERTY(BlueprintAssignable)
	FOnOuterAreaEndOverlapSignature Delegate_OnOuterAreaEndOverlap;
protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintNativeEvent)
	void OnSetAreaEnabled();
	UFUNCTION(BlueprintNativeEvent)
	void OnSetAreaDisabled();
	UFUNCTION(BlueprintNativeEvent)
	void OnAreaBeginOverlap(UShapeComponent* SelfComponent, AActor* OtherActor);
	UFUNCTION(BlueprintNativeEvent)
	void OnAreaEndOverlap(UShapeComponent* SelfComponent, AActor* OtherActor);
	UFUNCTION(BlueprintNativeEvent)
	void OnInnerAreaBeginOverlap(AActor* OtherActor);
	UFUNCTION(BlueprintNativeEvent)
	void OnInnerAreaEndOverlap(AActor* OtherActor);
	UFUNCTION(BlueprintNativeEvent)
	void OnOuterAreaBeginOverlap(AActor* OtherActor);
	UFUNCTION(BlueprintNativeEvent)
	void OnOuterAreaEndOverlap(AActor* OtherActor);

public:
	virtual void OnProgressLogicGateEnabled_Implementation() override;
	virtual void OnProgressLogicGateDisabled_Implementation() override;
};
