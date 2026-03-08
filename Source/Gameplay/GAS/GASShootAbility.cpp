#include "GASShootAbility.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "GameFramework/Character.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Components/AudioComponent.h"
#include "DrawDebugHelpers.h"

UGASShootAbility::UGASShootAbility()
{
	// 设置默认值
	ShootDamage = 20.0f;
	TraceRadius = 10.0f;
	bUseCameraTrace = true;
	bNeedAim = false;
	AttackRange = 3000.0f;
	CooldownDuration = 0.5f;

	// 设置能力标签
	FGameplayTagContainer AbilityTags;
	AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Shoot")));
	AbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("Ability.Attack")));
	AbilityTags = AbilityTags;

	// 设置取消能力标签
	FGameplayTagContainer CancelAbilityTags;
	CancelAbilityTags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Dead")));
	CancelAbilityTags = CancelAbilityTags;

	// 设置激活所有者标签
	FGameplayTagContainer ActivationOwnedTags;
	ActivationOwnedTags.AddTag(FGameplayTag::RequestGameplayTag(FName("State.Reloading")));
	ActivationOwnedTags = ActivationOwnedTags;

	// 设置输入ID（需要在蓝图中配置）
	// InputID = 0;
}

void UGASShootAbility::ActivateAbility(const FGameplayAbilitySpecHandle Handle, const FGameplayAbilityActorInfo* ActorInfo, const FGameplayAbilityActivationInfo ActivationInfo, const FGameplayEventData* TriggerEventData)
{
	if (!CommitAbility(Handle, ActorInfo, ActivationInfo))
	{
		EndAbility(Handle, ActorInfo, ActivationInfo, true, true);
		return;
	}

	// 播放射击事件
	OnShootStarted();

	// 执行射击
	Shoot();

	Super::ActivateAbility(Handle, ActorInfo, ActivationInfo, TriggerEventData);
}

void UGASShootAbility::Shoot()
{
	// 执行射线检测
	FHitResult HitResult;
	bool bHit = PerformLineTrace(HitResult);

	if (bHit && HitResult.GetActor())
	{
		// 命中目标
		CachedHitResult = HitResult;

		// 应用伤害
		ApplyDamageToTarget(HitResult.GetActor(), HitResult);

		// 播放命中事件
		OnTargetHit(HitResult);
	}
	else
	{
		// 未命中
		FVector TraceEnd = HitResult.TraceEnd;
		OnMiss(TraceEnd);
	}

	// 播放射击音效
	if (ShootSound)
	{
		if (AActor* Owner = GetOwningActorFromActorInfo())
		{
			UGameplayStatics::PlaySoundAtLocation(this, ShootSound, Owner->GetActorLocation());
		}
	}
}

bool UGASShootAbility::PerformLineTrace(FHitResult& OutHitResult)
{
	if (!CurrentActorInfo || !CurrentActorInfo->AvatarActor.IsValid())
	{
		return false;
	}

	AActor* Owner = CurrentActorInfo->AvatarActor.Get();
	FVector StartLocation;
	FVector Direction;

	if (bUseCameraTrace && CurrentActorInfo->PlayerController.IsValid())
	{
		// 从摄像机视角发射射线
		FVector CameraLocation;
		FRotator CameraRotation;
		CurrentActorInfo->PlayerController->GetPlayerViewPoint(CameraLocation, CameraRotation);

		StartLocation = CameraLocation;
		Direction = CameraRotation.Vector();

		// 从角色位置重新开始射线（避免从摄像机内部开始）
		FVector CharacterLocation = Owner->GetActorLocation();
		StartLocation.Z = CharacterLocation.Z;
	}
	else
	{
		// 从角色朝向发射射线
		StartLocation = Owner->GetActorLocation();
		FRotator ActorRotation = Owner->GetActorRotation();
		Direction = ActorRotation.Vector();
	}

	FVector EndLocation = StartLocation + (Direction * AttackRange);

	// 执行射线检测
	TArray<AActor*> ActorsToIgnore;
	ActorsToIgnore.Add(Owner);

	bool bHit = UKismetSystemLibrary::LineTraceSingle(
		Owner,
		StartLocation,
		EndLocation,
		UEngineTypes::ConvertToTraceType(ECC_Pawn),
		false,
		ActorsToIgnore,
		EDrawDebugTrace::None,
		OutHitResult,
		true,
		FLinearColor::Red,
		FLinearColor::Green,
		5.0f
	);

	return bHit;
}

void UGASShootAbility::ApplyDamageToTarget(AActor* Target, const FHitResult& HitResult)
{
	if (!Target || !CurrentActorInfo)
	{
		return;
	}

	// 获取目标的能力系统组件
	UAbilitySystemComponent* TargetASC = Target->FindComponentByClass<UAbilitySystemComponent>();
	if (!TargetASC)
	{
		return;
	}

	// 创建伤害效果规范
	FGameplayEffectSpecHandle SpecHandle = MakeOutgoingGameplayEffectSpec(UClass(), 1.0f);
	if (SpecHandle.IsValid())
	{
		FGameplayEffectSpec* Spec = SpecHandle.Data.Get();

		// 设置伤害值
		Spec->SetSetByCallerMagnitude(FGameplayTag::RequestGameplayTag(FName("Data.Damage")), ShootDamage);

		// 设置上下文信息
		FGASGameplayEffectContext* GASContext = static_cast<FGASGameplayEffectContext*>(Spec->GetContext().Get());
		if (GASContext)
		{
			GASContext->HitLocation = HitResult.Location;
			GASContext->AddHitResult(HitResult);
		}

		// 应用效果
		TargetASC->ApplyGameplayEffectSpecToSelf(*Spec);
	}
}