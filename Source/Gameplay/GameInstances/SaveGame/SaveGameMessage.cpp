#include "SaveGameMessage.h"
#include "NativeGameplayTags.h"

UE_DEFINE_GAMEPLAY_TAG_COMMENT(MSG_RequestSaveGame, "Gameplay.Event.SaveGame.RequestSaveGame","Message to Save Game.");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(MSG_RequestLoadGame, "Gameplay.Event.SaveGame.RequestLoadGame","Message to Load Game.");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(MSG_BeforeSaveGame, "Gameplay.Event.SaveGame.BeforeSaveGame","Message to broadcast: before saving game.");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(MSG_PreSaveGame, "Gameplay.Event.SaveGame.PreSaveGame","Message to broadcast: begin saving game.");
UE_DEFINE_GAMEPLAY_TAG_COMMENT(MSG_PostLoadGame, "Gameplay.Event.SaveGame.PostLoadGame","Message to broadcast: finish loading game.");