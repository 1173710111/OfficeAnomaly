#pragma once

#include "BattleComponent.h"

#include "Components/Spawner/SpawnedUnitComponent.h"
#include "GameFramework/Character.h"
#include "GameInstances/StateMachine/GlobalStateMachineSubsystem.h"
#include "GameInstances/UI/GameUISubsystem.h"
#include "Global/GlobalEventStateMachines.h"
#include "Interfaces/BattleInterface.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Perception/AISense_Damage.h"

UBattleComponent::UBattleComponent(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer), BattleData(), WeaponConfig()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = true;
}

bool UBattleComponent::CanAttack()
{
	if (HasState(EBattleStateType::Sprint) || HasState(EBattleStateType::Dead))
		return false;
	
	return !WeaponConfig.bNeedAimToAttack || HasState(EBattleStateType::Aim);
}

void UBattleComponent::DoAttack()
{
	if (!CanAttack())
		return;

	AActor* Owner = GetOwner();

	if (const ACharacter* Character = Cast<ACharacter>(Owner))
	{
		float Range = 3000;
		
		FVector Direction;
		const FVector AttackStartLoc = Character->GetMesh()->GetSocketLocation(FName("hand_r"));
		if (const APlayerController* PlayerController = Cast<APlayerController>(Character->GetController()))
		{
			// 如果是玩家，先从屏幕中心打射线预判预期落点，再从手上射出
			FVector CameraLocation;
			FRotator CameraRotation;
			PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);
			FHitResult HitResult;
			GetWorld()->LineTraceSingleByChannel(HitResult, CameraLocation, CameraLocation + CameraRotation.Vector() * Range, ECollisionChannel::ECC_WorldDynamic);
			if (const AActor* HitActor = HitResult.GetActor(); HitActor && HitActor != Owner)
				Direction = HitResult.Location - AttackStartLoc;
			else
				Direction = CameraRotation.Vector();
		}
		else if (const AController* Controller = Cast<AController>(Character->GetController()))
		{
			Direction = Controller->GetControlRotation().Vector();
		}

		if (!Direction.IsZero())
		{
			Direction.Normalize();
			FHitResult HitResult;
			FCollisionQueryParams QueryParams = FCollisionQueryParams::DefaultQueryParam;
			QueryParams.AddIgnoredActor(Owner);
			GetWorld()->LineTraceSingleByChannel(HitResult, AttackStartLoc, AttackStartLoc + Direction * Range, ECollisionChannel::ECC_WorldDynamic, QueryParams);
			
			if (AActor* HitActor = HitResult.GetActor(); HitActor && HitActor != Owner)
			{
				UE_LOG(LogTemp, Log, TEXT("Hit Actor: %s"), *HitActor->GetPathName())
				
				UBattleComponent* BattleComponent = HitActor->GetComponentByClass<UBattleComponent>();
				if (BattleComponent)
				{
					BattleComponent->BeAttacked(FBattleAttackInfo{.Damage = WeaponConfig.Damage});
				}

				UAISense_Damage::ReportDamageEvent(this, HitActor, Owner, WeaponConfig.Damage, AttackStartLoc, HitResult.Location);
				if (Owner->Implements<UBattleInterface>())
				{
					IBattleInterface::Execute_HitTarget(Owner, BattleComponent != nullptr, HitResult.Location);
				}

				Range = (HitResult.Location - AttackStartLoc).Size();
			}
		
			if (Owner->Implements<UBattleInterface>())
			{
				IBattleInterface::Execute_Shoot(Owner, Direction, Range);
			}
		}
	}
}

void UBattleComponent::AttackTarget(AActor* Target)
{
	if (UBattleComponent* BattleComponent = Target->GetComponentByClass<UBattleComponent>())
	{
		BattleComponent->BeAttacked(FBattleAttackInfo{.Damage = WeaponConfig.Damage});
	}
}

void UBattleComponent::BeAttacked(FBattleAttackInfo AttackInfo)
{
	BattleData.Attributes[(int)EAttributeType::Health] -= AttackInfo.Damage;
	HealPendingTime = BattleData.Attributes[(int)EAttributeType::HealTimeAfterDamaged];
	if (GetOwner()->Implements<UBattleInterface>())
	{
		IBattleInterface::Execute_BeAttacked(GetOwner(), AttackInfo);
	}
	
	if (BattleData.Attributes[(int)EAttributeType::Health] <= 0)
	{
		Dead();
	}
}

void UBattleComponent::Dead()
{
	SetState(EBattleStateType::Dead, true);
	if (GetOwner()->Implements<UBattleInterface>())
	{
		IBattleInterface::Execute_Dead(GetOwner());
	}

	if (APawn* Pawn = Cast<APawn>(GetOwner()); Pawn && Cast<APlayerController>(Pawn->GetController()))
	{
		UGlobalStateMachineSubsystem::Get(this).StartEventStateMachine(EventSM_ResetWorld);
	}

	if (USpawnedUnitComponent* SpawnedUnitComponent = GetOwner()->GetComponentByClass<USpawnedUnitComponent>())
	{
		SpawnedUnitComponent->OnSpawnerUnitDead.Broadcast();
	}
}

bool UBattleComponent::HasState(EBattleStateType BattleState) const
{
	return BattleData.BattleStates[(int)BattleState] != 0;
}

void UBattleComponent::SetState(EBattleStateType BattleState, bool bIsEnabled)
{
	if (HasState(BattleState) == bIsEnabled)
		return;

	switch (BattleState)
	{
	case EBattleStateType::Sprint:
		if (HasState(EBattleStateType::CanOnlyWalk))
			bIsEnabled = false;
		if (bIsEnabled)
			SetState(EBattleStateType::Walk, false);
		break;

	case EBattleStateType::Walk:
		if (HasState(EBattleStateType::CanOnlyWalk))
			bIsEnabled = true;
		break;

	case EBattleStateType::CanOnlyWalk:
		if (bIsEnabled)
		{
			SetState(EBattleStateType::Sprint, false);
			SetState(EBattleStateType::Walk, true);
		}
		break;
		
	default:
		break;
	}
	BattleData.BattleStates[(int)BattleState] = bIsEnabled;
	if (GetOwner()->Implements<UBattleInterface>())
	{
		IBattleInterface::Execute_OnSetBattleState(GetOwner(), BattleState, bIsEnabled);
	}
}

void UBattleComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	if (HasState(EBattleStateType::EquipWeapon) && !HasState(EBattleStateType::Aim) && WeaponConfig.ReturnToRelaxTimer > 0)
	{
		WeaponConfig.ReturnToRelaxTimer -= DeltaTime;
		if (WeaponConfig.ReturnToRelaxTimer <= 0)
			SetState(EBattleStateType::EquipWeapon, false);
	}

	if (HealPendingTime >= 0)
	{
		HealPendingTime -= DeltaTime;
	}
	else if (BattleData.Attributes[(int)EAttributeType::Health] < BattleData.Attributes[(int)EAttributeType::MaxHealth])
	{
		BattleData.Attributes[(int)EAttributeType::Health] += DeltaTime * BattleData.Attributes[(int)EAttributeType::HealRate];
		if (BattleData.Attributes[(int)EAttributeType::Health] > BattleData.Attributes[(int)EAttributeType::MaxHealth])
			BattleData.Attributes[(int)EAttributeType::Health] = BattleData.Attributes[(int)EAttributeType::MaxHealth];
	}

	if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
	{
		if (APlayerController* PlayerController = Cast<APlayerController>(Character->Controller))
		{
			if (BattleData.Attributes[(int)EAttributeType::Health] < BattleData.Attributes[(int)EAttributeType::MaxHealth])
			{
				UGameUISubsystem::Get(this).UpdateHealth(BattleData.Attributes[(int)EAttributeType::Health], BattleData.Attributes[(int)EAttributeType::MaxHealth]);
				UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::HealthBar, true);
			}
			else
			{
				UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::HealthBar, false);
			}
			
			if (HasState(EBattleStateType::Aim) && !HasState(EBattleStateType::Sprint) && !HasState(EBattleStateType::Dead))
			{
				UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::FrontPoint, true);
			}
			else
			{
				UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::FrontPoint, false);
			}
		}
		else
		{
			if (BattleData.Attributes[(int)EAttributeType::Health] < BattleData.Attributes[(int)EAttributeType::MaxHealth])
			{
				UGameUISubsystem::Get(this).UpdateBossHealth(BattleData.Attributes[(int)EAttributeType::Health], BattleData.Attributes[(int)EAttributeType::MaxHealth]);
				UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::BossHealthBar, true);
			}
			else
			{
				UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::BossHealthBar, false);
			}
		}
	}
}

void UBattleComponent::BeginPlay()
{
	Super::BeginPlay();
	UGameplayMessageSubsystem::Get(this).RegisterListener(MSG_ResetWorld, this, &ThisClass::OnResetWorld);

	BattleData.Attributes[(int)EAttributeType::Health] = BattleData.Attributes[(int)EAttributeType::MaxHealth] = BattleAttributeConfig.MaxHealth;
	BattleData.Attributes[(int)EAttributeType::HealRate] = BattleAttributeConfig.HealRate;
	BattleData.Attributes[(int)EAttributeType::HealTimeAfterDamaged] = BattleAttributeConfig.HealPendingTime;
}

void UBattleComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (ACharacter* Character = Cast<ACharacter>(GetOwner()))
	{
		if (APlayerController* PlayerController = Cast<APlayerController>(Character->Controller))
		{
			UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::HealthBar, false);
		}
		else
		{
			UGameUISubsystem::Get(this).SetUIEnabled(EGameUIType::BossHealthBar, false);
		}
	}
	UGameplayMessageSubsystem::Get(this).UnregisterListener(this);
	Super::EndPlay(EndPlayReason);
}

void UBattleComponent::OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld)
{
	BattleData.Attributes[(int)EAttributeType::Health] = BattleData.Attributes[(int)EAttributeType::MaxHealth];
	
	for (int i = 0; i < (int)EBattleStateType::Max; ++i)
	{
		SetState((EBattleStateType)i, false);
	}
}

void UBattleComponent::ResetWeaponReturnToRelaxTimer()
{
	WeaponConfig.ReturnToRelaxTimer = WeaponConfig.ReturnToRelaxTimeConfig;
}
