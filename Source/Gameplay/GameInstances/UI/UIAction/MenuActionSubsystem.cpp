#include "MenuActionSubsystem.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameInstances/LevelManager/GameplayLevelSettings.h"
#include "GameInstances/LevelManager/LevelManagerSubsystem.h"
#include "GameInstances/SaveGame/SaveGameSubsystem.h"
#include "GameInstances/UI/GameUIMessage.h"
#include "GameInstances/UI/GameUISubsystem.h"
#include "Kismet/GameplayStatics.h"

void UMenuActionSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Super::Initialize(Collection);
	
	UGameplayMessageSubsystem& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	
	GameplayMessageSubsystem.RegisterListener(MSG_UIMainMenu_NewGame, this, &ThisClass::OnUIMainMenuNewGame);
	GameplayMessageSubsystem.RegisterListener(MSG_UIMainMenu_QuitGame, this, &ThisClass::OnUIMainMenuQuitGame);
	
	GameplayMessageSubsystem.RegisterListener(MSG_UIEscMenu_ExitToMainMenu, this, &ThisClass::OnUIEscMenuExitToMainMenu);
	GameplayMessageSubsystem.RegisterListener(MSG_UIEscMenu_QuitGame, this, &ThisClass::OnUIEscMenuQuitGame);
}

void UMenuActionSubsystem::Deinitialize()
{
	Super::Deinitialize();
	
}

void UMenuActionSubsystem::QuitGame()
{
	UKismetSystemLibrary::ExecuteConsoleCommand(GetWorld(), TEXT("quit"));
}

void UMenuActionSubsystem::OnUIMainMenuNewGame(FGameplayTag Channel,
                                               const FMsgUIMainMenuNewGame& MsgUIMainMenuNewGame)
{
	auto& SaveGameSubsystem = USaveGameSubsystem::Get(this);
	const FName StartLevelIdentifier = GetDefault<UGameplayLevelSettings>()->GameplayStartLevelIdentifier;
	FString NewGameSaveName = SaveGameSubsystem.CreateNewGameSave(StartLevelIdentifier);
	if (SaveGameSubsystem.LoadGame(FMsgRequestLoadGame{.SlotName = NewGameSaveName}))
		UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::MainMenu, false);
}

void UMenuActionSubsystem::OnUIMainMenuQuitGame(FGameplayTag Channel, const FMsgUIMainMenuQuitGame& MsgUIMainMenuQuitGame)
{
	QuitGame();
}

void UMenuActionSubsystem::OnUIEscMenuExitToMainMenu(FGameplayTag Channel,
	const FMsgUIEscMenuExitToMainMenu& MsgUIEscMenuExitToMainMenu)
{
	const FName MainMenuLevelIdentifier = GetDefault<UGameplayLevelSettings>()->MainMenuLevelIdentifier;
	ULevelManagerSubsystem::Get(this).OpenLevel(MainMenuLevelIdentifier);
}

void UMenuActionSubsystem::OnUIEscMenuQuitGame(FGameplayTag Channel, const FMsgUIEscMenuQuitGame& MsgUIEscMenuQuitGame)
{
	QuitGame();
}
