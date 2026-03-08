#pragma once

#include "GameplayTagContainer.h"
#include "NativeGameplayTags.h"
#include "SaveGameObject.h"
#include "SaveGameMessage.generated.h"

UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_RequestSaveGame);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_RequestLoadGame);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_BeforeSaveGame);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_PreSaveGame);
UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_PostLoadGame);

USTRUCT(BlueprintType)
struct FMsgRequestSaveGame
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite)
	FString SlotName;
};

USTRUCT(BlueprintType)
struct FMsgRequestLoadGame
{
	GENERATED_BODY()
	
	UPROPERTY(BlueprintReadWrite)
	FString SlotName;
};

USTRUCT(BlueprintType)
struct FMsgRequestQueryGameList
{
	GENERATED_BODY()
};
USTRUCT(BlueprintType)
struct FMsgRequestDeleteGame
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	FString SlotName;
};

USTRUCT()
struct FMsgBeforeSaveGame
{
	GENERATED_BODY()
};

USTRUCT()
struct FMsgPreSaveGame
{
	GENERATED_BODY()

	UPROPERTY()
	USaveGameObject* SaveGameObject = nullptr;
};

USTRUCT()
struct FMsgPostLoadGame
{
	GENERATED_BODY()

	UPROPERTY()
	const USaveGameObject* SaveGameObject = nullptr;
};