#include "GameplayPlayerController.h"
#include "EnhancedInputComponent.h"
#include "GameInstances/UI/GameUISubsystem.h"

void AGameplayPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(InputComponent))
	{
		if (IA_Esc)
		{
			EnhancedInput->BindAction(IA_Esc, ETriggerEvent::Triggered, this, &ThisClass::OnEscPressed);
		}
	}
}

void AGameplayPlayerController::OnEscPressed()
{
	UGameUISubsystem::Get(this).ToggleEscMenu();
}
