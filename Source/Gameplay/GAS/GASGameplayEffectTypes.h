#pragma once

#include "CoreMinimal.h"
#include "AbilitySystemComponent.h"
#include "GameplayEffectTypes.h"
#include "GASGameplayEffectTypes.generated.h"

USTRUCT(BlueprintType)
struct FGASGameplayEffectContext : public FGameplayEffectContext
{
	GENERATED_BODY()

	FGASGameplayEffectContext()
		: FGameplayEffectContext()
		, HitLocation(FVector::ZeroVector)
		, bIsCriticalHit(false)
	{
	}

	FVector HitLocation;
	bool bIsCriticalHit;

	virtual UScriptStruct* GetScriptStruct() const override
	{
		return FGASGameplayEffectContext::StaticStruct();
	}

	virtual FGASGameplayEffectContext* Duplicate() const override
	{
		FGASGameplayEffectContext* NewContext = new FGASGameplayEffectContext();
		*NewContext = *this;
		if (GetHitResult())
		{
			NewContext->AddHitResult(*GetHitResult(), true);
		}
		return NewContext;
	}

	virtual bool NetSerialize(FArchive& Ar, class UPackageMap* Map, bool& bOutSuccess) override
	{
		bool bWasHitResultValid = (HitResult.IsValid());
		Ar << bWasHitResultValid;
		if (bWasHitResultValid)
		{
			Ar << *HitResult;
		}
		
		Ar << HitLocation;
		Ar << bIsCriticalHit;

		bOutSuccess = true;
		return true;
	}
};

template<>
struct TStructOnScopeFactory<FGASGameplayEffectContext>
{
	static FGameplayEffectContext* Create()
	{
		return new FGASGameplayEffectContext();
	}
};