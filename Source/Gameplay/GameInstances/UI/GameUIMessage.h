#pragma once

#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"
#include "GameUIMessage.generated.h"

UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_UIMainMenu_QuitGame);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_UIMainMenu_NewGame);

UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_UIEscMenu_ExitToMainMenu);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_UIEscMenu_QuitGame);

USTRUCT(Blueprintable)
struct FMsgUIMainMenuNewGame
{
	GENERATED_BODY()
};

USTRUCT(Blueprintable)
struct FMsgUIMainMenuQuitGame
{
	GENERATED_BODY()
};

USTRUCT(Blueprintable)
struct FMsgUIEscMenuExitToMainMenu
{
	GENERATED_BODY()
};

USTRUCT(Blueprintable)
struct FMsgUIEscMenuQuitGame
{
	GENERATED_BODY()
};

// USTRUCT(Blueprintable)
// struct FMsgRequestReturnToMainMenu
// {
// 	GENERATED_BODY()
// };