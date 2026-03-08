#pragma once

#include "BattleTypes.generated.h"

UENUM(BlueprintType)
enum class EAttributeType : uint8
{
	Health,
	MaxHealth,
	Damage,
	HealTimeAfterDamaged,
	HealRate,
	Max					UMETA(Hidden),
};

UENUM(BlueprintType)
enum class EBattleStateType : uint8
{
	CanOnlyWalk,
	Sprint,
	Walk,
	EquipWeapon,
	Aim,
	Dead,
	Max					UMETA(Hidden),
};

USTRUCT()
struct FBattleDataCollection
{
	GENERATED_BODY()

	UPROPERTY()
	float Attributes[(int)EAttributeType::Max];
	
	UPROPERTY()
	int BattleStates[(int)EBattleStateType::Max];
};

USTRUCT(BlueprintType)
struct FBattleAttackInfo
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadWrite)
	float Damage;
};

USTRUCT(BlueprintType)
struct FBattleAttributeConfig
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere)
	float MaxHealth = 100;

	UPROPERTY(EditAnywhere)
	float HealRate = 10;

	UPROPERTY(EditAnywhere)
	float HealPendingTime = 1;
};

USTRUCT(BlueprintType)
struct FWeaponConfig
{
	GENERATED_BODY()

	// UPROPERTY(EditAnywhere, BlueprintReadOnly)
	// UDataAsset OverlayPoseDataAsset;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float Damage;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	bool bNeedAimToAttack;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	float ReturnToRelaxTimeConfig;

	UPROPERTY(Transient, BlueprintReadWrite)
	float ReturnToRelaxTimer;
};
