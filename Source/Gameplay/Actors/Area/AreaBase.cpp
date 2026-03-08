#include "AreaBase.h"

#include "Components/ShapeComponent.h"
#include "GameFramework/Character.h"

void AAreaBase::SetAreaEnabled(bool bIsEnabled)
{
	if (bIsEnabled)
		SetAreaEnabledImpl();
	else
		SetAreaDisabledImpl();
}

void AAreaBase::SetAreaEnabledImpl()
{
	if (bIsAreaInit && bIsAreaEnabled)
		return;

	bIsAreaInit = true;
	bIsAreaEnabled = true;
	TInlineComponentArray<UActorComponent*> ComponentsByClass;
	GetComponents(UShapeComponent::StaticClass(), ComponentsByClass);
	for (auto* Comp : ComponentsByClass)
	{
		if (auto* ShapeComp = Cast<UShapeComponent>(Comp))
		{
			if (ShapeComp->ComponentHasTag(InnerShapeTag)) OverlapShapeFlags.FindOrAdd(ShapeComp) |= FAreaShapeFlag::Enum::InnerShape;
			if (ShapeComp->ComponentHasTag(OuterShapeTag)) OverlapShapeFlags.FindOrAdd(ShapeComp) |= FAreaShapeFlag::Enum::OuterShape;
			if (OverlapShapeFlags.Contains(ShapeComp))
			{
				ShapeComp->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnShapeBeginOverlap);
				ShapeComp->OnComponentEndOverlap.AddDynamic(this, &ThisClass::OnShapeEndOverlap);
			}
			ShapeComp->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
			ShapeComp->SetCollisionEnabled(ECollisionEnabled::Type::QueryOnly);
			
			TArray<UPrimitiveComponent*> OverlappingComponents;
			ShapeComp->GetOverlappingComponents(OverlappingComponents);
			for (UPrimitiveComponent* OtherComp : OverlappingComponents)
			{
				OnShapeBeginOverlap(ShapeComp, OtherComp->GetOwner(), OtherComp, -1, false, FHitResult());
			}
		}
	}
	Delegate_OnSetAreaEnabled.Broadcast();
	OnSetAreaEnabled();
}

void AAreaBase::SetAreaDisabledImpl()
{
	if (bIsAreaInit && !bIsAreaEnabled)
		return;
	
	bIsAreaInit = true;
	bIsAreaEnabled = false;
	TArray<UShapeComponent*> OverlapShapes;
	if (OverlapShapeFlags.GetKeys(OverlapShapes))
	{
		for (auto* ShapeComp : OverlapShapes)
		{
			ShapeComp->SetCollisionEnabled(ECollisionEnabled::Type::NoCollision);
			ShapeComp->OnComponentBeginOverlap.RemoveDynamic(this, &ThisClass::OnShapeBeginOverlap);
			ShapeComp->OnComponentEndOverlap.RemoveDynamic(this, &ThisClass::OnShapeEndOverlap);
		}
	}
	OverlapShapeFlags.Reset();
	Delegate_OnSetAreaDisabled.Broadcast();
	OnSetAreaDisabled();
}

bool AAreaBase::IsOtherActorDetective(AActor* OtherActor) const
{
	switch (DetectObjectType)
	{
		case EAreaDetectObjectType::Player:
			if (const ACharacter* Character = Cast<ACharacter>(OtherActor))
			{
				if (const AController* Controller = Character->GetController())
				{
					if (Controller->IsPlayerController())
					{
						return true;
					}
				}
			}
		break;

		default:
			return false;
	}
	return false;
}

void AAreaBase::OnShapeBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp,
                                    int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (UShapeComponent* ShapeComp = Cast<UShapeComponent>(OverlappedComponent))
	{
		if (IsOtherActorDetective(OtherActor))
		{
			// BeginPlay的处理可能导致重复添加Actor进入记录，这里防止重复添加
			// TODO: Review BeginPlay() 中的初始化逻辑
			auto& OverlappedActors = ShapeOverlappedActors.FindOrAdd(ShapeComp).OverlappedActor;
			if (!OverlappedActors.Contains(OtherActor))
			{
				OverlappedActors.Add(OtherActor);
				const int Count = ++AreaOverlappedActorCounts.FindOrAdd(OtherActor);
				AreaOverlappedActors.Add(OtherActor);
				FAreaShapeFlag::Flags EventFlag = 0;
				const auto* Flags = OverlapShapeFlags.Find(ShapeComp);
				if (Flags)
				{
					if (*Flags & FAreaShapeFlag::Enum::InnerShape && !InnerAreaOverlappedActors.Contains(OtherActor))
					{
						InnerAreaOverlappedActors.Add(OtherActor);
						EventFlag |= FAreaShapeFlag::Enum::InnerShape;
					}
					if (*Flags & FAreaShapeFlag::Enum::OuterShape && !OuterAreaOverlappedActors.Contains(OtherActor))
					{
						OuterAreaOverlappedActors.Add(OtherActor);
						EventFlag |= FAreaShapeFlag::Enum::OuterShape;
					}
				}
			
				if (Count == 1)
				{
					Delegate_OnAreaBeginOverlap.Broadcast(ShapeComp, OtherActor);
					OnAreaBeginOverlap(ShapeComp, OtherActor);
				}
				if (EventFlag)
				{
					if (EventFlag & FAreaShapeFlag::Enum::InnerShape)
					{
						Delegate_OnInnerAreaBeginOverlap.Broadcast(OtherActor);
						OnInnerAreaBeginOverlap(OtherActor);
					}
					if (EventFlag & FAreaShapeFlag::Enum::OuterShape)
					{
						Delegate_OnOuterAreaBeginOverlap.Broadcast(OtherActor);
						OnOuterAreaBeginOverlap(OtherActor);
					}
				}
			}
		}
	}
}

void AAreaBase::OnShapeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (!AreaOverlappedActors.Contains(OtherActor))
		return;
	
	if (UShapeComponent* ShapeComp = Cast<UShapeComponent>(OverlappedComponent); ShapeComp && !ShapeComp->IsOverlappingActor(OtherActor))
	{
		if (auto* OverlappedInfo = ShapeOverlappedActors.Find(ShapeComp); OverlappedInfo && OverlappedInfo->OverlappedActor.Contains(OtherActor))
		{
			OverlappedInfo->OverlappedActor.Remove(OtherActor);
			if (OverlappedInfo->OverlappedActor.IsEmpty())
				ShapeOverlappedActors.Remove(ShapeComp);
			
			// 前面判断了 AreaOverlappedActors.Contains，所以这里不再检查 IsOtherActorDetective
			// if (IsOtherActorDetective(OtherActor))
			{
				auto& Count = AreaOverlappedActorCounts[OtherActor];
				if (Count--; !Count)
				{
					AreaOverlappedActorCounts.Remove(OtherActor);
					AreaOverlappedActors.Remove(OtherActor);
				}
				const auto* Flags = OverlapShapeFlags.Find(ShapeComp);
				if (Flags)
				{
					if (*Flags & FAreaShapeFlag::Enum::InnerShape) InnerAreaOverlappedActors.Remove(OtherActor);
					if (*Flags & FAreaShapeFlag::Enum::OuterShape) OuterAreaOverlappedActors.Remove(OtherActor);
				}

				if (!Count)
				{
					Delegate_OnAreaEndOverlap.Broadcast(ShapeComp, OtherActor);
					OnAreaEndOverlap(ShapeComp, OtherActor);
				}
				if (Flags)
				{
					if (*Flags & FAreaShapeFlag::Enum::InnerShape)
					{
						Delegate_OnInnerAreaEndOverlap.Broadcast(OtherActor);
						OnInnerAreaEndOverlap(OtherActor);
					}
					if (*Flags & FAreaShapeFlag::Enum::OuterShape)
					{
						Delegate_OnOuterAreaEndOverlap.Broadcast(OtherActor);
						OnOuterAreaEndOverlap(OtherActor);
					}
				}
			}
		}
	}
}

AAreaBase::AAreaBase(FObjectInitializer const & ObjectInitializer) : AGameplayActor(ObjectInitializer),
	bAutoEnabledOnBeginPlay(true), bIsAreaInit(false), bIsAreaEnabled(false)
{
}

void AAreaBase::BeginPlay()
{
	Super::BeginPlay();

	// 事件可能导致 AreaEnable 设置在 BeginPlay 前，此时就不能再按照 AutoEnabledOnBeginPlay 设置状态了
	if (bAutoEnabledOnBeginPlay && !bIsAreaInit)
		SetAreaEnabled(true);
}

void AAreaBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	SetAreaEnabled(false);
	bIsAreaInit = false;
}

void AAreaBase::OnProgressLogicGateEnabled_Implementation()
{
	SetAreaEnabled(true);
}

void AAreaBase::OnProgressLogicGateDisabled_Implementation()
{
	SetAreaEnabled(false);
}

void AAreaBase::OnSetAreaEnabled_Implementation() {}
void AAreaBase::OnSetAreaDisabled_Implementation() {}
void AAreaBase::OnAreaBeginOverlap_Implementation(UShapeComponent* SelfComponent, AActor* OtherActor) {}
void AAreaBase::OnAreaEndOverlap_Implementation(UShapeComponent* SelfComponent, AActor* OtherActor) {}
void AAreaBase::OnInnerAreaBeginOverlap_Implementation(AActor* OtherActor) {}
void AAreaBase::OnInnerAreaEndOverlap_Implementation(AActor* OtherActor) {}
void AAreaBase::OnOuterAreaBeginOverlap_Implementation(AActor* OtherActor) {}
void AAreaBase::OnOuterAreaEndOverlap_Implementation(AActor* OtherActor) {}