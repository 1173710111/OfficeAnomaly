#pragma once

#include "GameplayTagContainer.h"
#include "GASTags.generated.h"

USTRUCT(BlueprintType)
struct FGASTag
{
	GENERATED_BODY()

	// 属性相关标签
	static const FGameplayTag State_Dead;
	static const FGameplayTag State_Aiming;
	static const FGameplayTag State_Reloading;
	static const FGameplayTag State_Sprinting;

	// 技能相关标签
	static const FGameplayTag Ability_Attack;
	static const FGameplayTag Ability_Shoot;
	static const FGameplayTag Ability_Heal;

	// 效果相关标签
	static const FGameplayTag Effect_Damage;
	static const FGameplayTag Effect_Heal;

	// 事件相关标签
	static const FGameplayTag Event_Hit;
	static const FGameplayTag Event_Death;
	static const FGameplayTag Event_Respawn;

	// 输入相关标签
	static const FGameplayTag Input_Ability_Shoot;
	static const FGameplayTag Input_Ability_Aim;
};