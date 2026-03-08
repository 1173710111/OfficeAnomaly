#pragma once

#include "Actors/Area/AreaBase.h"
#include "AreaComponentBase.generated.h"

DECLARE_LOG_CATEGORY_EXTERN(LogAreaComp, Log, All);

UCLASS(Abstract)
class UAreaComponentBase : public UActorComponent
{
	GENERATED_BODY()
	
protected:
	UPROPERTY(Transient)
	AAreaBase* Owner;

	uint8 bShouldBindAreaEnabled;
	uint8 bShouldBindAreaOverlap;
	uint8 bShouldBindInnerAreaOverlap;
	uint8 bShouldBindOuterAreaOverlap;
	
	UFUNCTION()
	virtual void OnSetAreaEnabled(){}
	UFUNCTION()
	virtual void OnSetAreaDisabled(){}
	UFUNCTION()
	virtual void OnAreaBeginOverlap(UShapeComponent* FirstComponent, AActor* OtherActor){}
	UFUNCTION()
	virtual void OnAreaEndOverlap(UShapeComponent* FinalComponent, AActor* OtherActor){}
	UFUNCTION()
	virtual void OnInnerAreaBeginOverlap(AActor* OtherActor){}
	UFUNCTION()
	virtual void OnInnerAreaEndOverlap(AActor* OtherActor){}
	UFUNCTION()
	virtual void OnOuterAreaBeginOverlap(AActor* OtherActor){}
	UFUNCTION()
	virtual void OnOuterAreaEndOverlap(AActor* OtherActor){}

public:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
};