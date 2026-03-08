#pragma once
#include "InputAction.h"

#include "GameplayPlayerController.generated.h"

UCLASS()
class AGameplayPlayerController : public APlayerController
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	UInputAction* IA_Esc;

protected:
	virtual void SetupInputComponent() override;

private:
	void OnEscPressed();
};