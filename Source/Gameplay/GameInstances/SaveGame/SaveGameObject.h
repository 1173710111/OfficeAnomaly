#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "SaveGameObject.generated.h"

USTRUCT()
struct FSaveGameplayProgress
{
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<FGameplayTag> ProgressStageArray;
};

#pragma region StateMachineSaveStruct
USTRUCT()
struct FStateMachineSaveInfo
{
	GENERATED_BODY()

	UPROPERTY()
	TArray<FGuid> StateMachineActiveStates;
};

USTRUCT()
struct FActorStateMachineSaveInfo
{
	GENERATED_BODY()

	UPROPERTY()
	TMap<FGuid, FStateMachineSaveInfo> StateMachineInfos;
};
USTRUCT()
struct FGlobalStateMachineSaveInfo
{
	GENERATED_BODY()
	
	UPROPERTY()
	TMap<FGameplayTag, FStateMachineSaveInfo> StateMachineInfos;
};

USTRUCT()
struct FSaveStateMachines
{
	GENERATED_BODY()
	
	UPROPERTY()
	TMap<FGuid, FActorStateMachineSaveInfo> StateMachineActorInfos;
	
	UPROPERTY()
	FGlobalStateMachineSaveInfo GlobalStateMachineInfos;
};
#pragma endregion StateMachineSaveStruct

USTRUCT()
struct FSaveLevelInfo
{
	GENERATED_BODY()
	
	UPROPERTY()
	FName LevelIdentifier;
};

USTRUCT()
struct FSaveCheckPointInfo
{
	GENERATED_BODY()
	
	UPROPERTY()
	FName CheckPointTag;
};

/**
 * 
 */
UCLASS()
class GAMEPLAY_API USaveGameObject : public USaveGame
{
	GENERATED_BODY()
public:
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = Basic)
	FString SaveSlotName;

	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = Basic)
	FString SaveSlotTime;
	
	UPROPERTY()
	FSaveLevelInfo LevelInfo;
	
	UPROPERTY()
	FSaveCheckPointInfo CheckPointInfo;
	
	UPROPERTY()
	FSaveGameplayProgress GameplayProgressSave;
	
	UPROPERTY()
	FSaveStateMachines StateMachineSave;
};
