#pragma once

#include "NativeGameplayTags.h"
#include "GlobalMessageEvents.generated.h"

UE_DECLARE_GAMEPLAY_TAG_EXTERN(MSG_ResetWorld);

UENUM()
enum class EWorldResetType : uint8
{
	None,
	LoadArchive,
	EnterLevel,
	PlayerDead,
};

USTRUCT(BlueprintType)
struct FMsgResetWorld
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	EWorldResetType WorldResetType;
};