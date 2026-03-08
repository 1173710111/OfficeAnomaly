#pragma once
#include "GameplayTagContainer.h"
#include "GameInstances/UI/GameUIMessage.h"

#include "MenuActionSubsystem.generated.h"

UCLASS()
class UMenuActionSubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()

public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

private:
	void QuitGame();
	
private:
	void OnUIMainMenuNewGame(FGameplayTag Channel, const FMsgUIMainMenuNewGame& MsgUIMainMenuNewGame);
	void OnUIMainMenuQuitGame(FGameplayTag Channel, const FMsgUIMainMenuQuitGame& MsgUIMainMenuQuitGame);
	
	void OnUIEscMenuExitToMainMenu(FGameplayTag Channel, const FMsgUIEscMenuExitToMainMenu& MsgUIEscMenuExitToMainMenu);
	void OnUIEscMenuQuitGame(FGameplayTag Channel, const FMsgUIEscMenuQuitGame& MsgUIEscMenuQuitGame);
};