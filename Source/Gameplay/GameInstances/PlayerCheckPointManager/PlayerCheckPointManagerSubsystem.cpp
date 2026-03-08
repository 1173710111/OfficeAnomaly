#include "PlayerCheckPointManagerSubsystem.h"

#include "EngineUtils.h"
#include "GameplayCheckPointSettings.h"
#include "PlayerCheckPointTable.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "GameFramework/PlayerStart.h"
#include "GameInstances/GameplayProgress/GameplayProgressSubsystem.h"
#include "Global/GlobalMessageEvents.h"

DEFINE_LOG_CATEGORY(LogCheckPoint);

void UPlayerCheckPointManagerSubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UGameplayMessageSubsystem>();
	Super::Initialize(Collection);
	
	const FString PlayerCheckPointConfigTablePath = GetDefault<UGameplayCheckPointSettings>()->PlayerCheckPointConfigTable.ToString();
	if (const UDataTable* PlayerCheckPointConfigTable = LoadObject<UDataTable>(nullptr, *PlayerCheckPointConfigTablePath, nullptr, LOAD_None, nullptr))
	{
		static const FString ContextString(TEXT("UPlayerCheckPointManagerSubsystem::PopulateCheckPointListFromDataTable"));
		TArray<FPlayerCheckPointConfigRow*> PlayerCheckPointConfigRows;
		PlayerCheckPointConfigTable->GetAllRows(ContextString, PlayerCheckPointConfigRows);
	
		for (int index = 0; index < PlayerCheckPointConfigRows.Num(); ++index)
		{
			PlayerCheckPointConfigs.Add(*PlayerCheckPointConfigRows[index]);
		}
	}
	
	UGameplayMessageSubsystem& GameplayMessageSubsystem = UGameplayMessageSubsystem::Get(this);
	GameplayMessageSubsystem.RegisterListener(MSG_ResetWorld, this, &ThisClass::OnResetWorld);
}

void UPlayerCheckPointManagerSubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UPlayerCheckPointManagerSubsystem::ResetPlayerToCheckPoint()
{
	if (const auto* World = GetWorld())
	{
		if (auto* PC = World->GetFirstPlayerController())
		{
			if (auto PlayerPawn = PC->GetPawn(); IsValid(PlayerPawn))
			{
				TMap<FName, const APlayerStart*> PlayerStartMap;
				for (TActorIterator<APlayerStart> It(World); It; ++It)
				{
					if (const APlayerStart* Start = *It)
					{
						PlayerStartMap.Add(Start->PlayerStartTag, Start);
					}
				}
				const auto& GameplayProgressSubsystem = UGameplayProgressSubsystem::Get(this);
				for (int32 i = PlayerCheckPointConfigs.Num() - 1; i >= 0; --i)
				{
					auto& Config = PlayerCheckPointConfigs[i];
					if (!Config.ActiveProgressStage.IsValid() || GameplayProgressSubsystem.IsStageReached(Config.ActiveProgressStage))
					{
						if (const APlayerStart* PlayerStart = PlayerStartMap.FindRef(Config.PlayerCheckPointTag))
						{
							PC->SetControlRotation(PlayerStart->GetActorRotation());
							PlayerPawn->SetActorLocation(PlayerStart->GetActorLocation());
							PlayerPawn->FaceRotation(PlayerStart->GetActorRotation());
							if (ACharacter* Character = Cast<ACharacter>(PlayerPawn))
							{
								Character->GetCharacterMovement()->StopActiveMovement();
								// if (auto* Mesh = Character->GetMesh())
								// {	
								// 	World->GetTimerManager().SetTimerForNextTick([Mesh]()
								// 	{
								// 		if (IsValid(Mesh))
								// 		{
								// 			Mesh->InitAnim(true);
								// 		}
								// 	});
								// }
							}
							UE_LOG(LogCheckPoint, Log, TEXT("PlayerCheckPointManager: Player reset to player start with tag %s."), *Config.PlayerCheckPointTag.ToString())
							return;
						}
					}
				}
				UE_LOG(LogCheckPoint, Error, TEXT("PlayerCheckPointManager: PlayerStarts not found when reset world."))
			}
			else
			{
				UE_LOG(LogCheckPoint, Error, TEXT("PlayerCheckPointManager: PlayerPawn not found when reset world."))
			}
		}
		else
		{
			UE_LOG(LogCheckPoint, Error, TEXT("PlayerCheckPointManager: PlayerController not found when reset world."))
		}
	}
}

void UPlayerCheckPointManagerSubsystem::OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld)
{
	ResetPlayerToCheckPoint();
}
