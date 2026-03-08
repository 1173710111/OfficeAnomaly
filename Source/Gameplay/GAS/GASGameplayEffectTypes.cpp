#include "GASGameplayEffectTypes.h"

// 初始化静态标签
const FGameplayTag FGASTag::State_Dead = FGameplayTag::RequestGameplayTag(FName("State.Dead"));
const FGameplayTag FGASTag::State_Aiming = FGameplayTag::RequestGameplayTag(FName("State.Aiming"));
const FGameplayTag FGASTag::State_Reloading = FGameplayTag::RequestGameplayTag(FName("State.Reloading"));
const FGameplayTag FGASTag::State_Sprinting = FGameplayTag::RequestGameplayTag(FName("State.Sprinting"));

const FGameplayTag FGASTag::Ability_Attack = FGameplayTag::RequestGameplayTag(FName("Ability.Attack"));
const FGameplayTag FGASTag::Ability_Shoot = FGameplayTag::RequestGameplayTag(FName("Ability.Shoot"));
const FGameplayTag FGASTag::Ability_Heal = FGameplayTag::RequestGameplayTag(FName("Ability.Heal"));

const FGameplayTag FGASTag::Effect_Damage = FGameplayTag::RequestGameplayTag(FName("Effect.Damage"));
const FGameplayTag FGASTag::Effect_Heal = FGameplayTag::RequestGameplayTag(FName("Effect.Heal"));

const FGameplayTag FGASTag::Event_Hit = FGameplayTag::RequestGameplayTag(FName("Event.Hit"));
const FGameplayTag FGASTag::Event_Death = FGameplayTag::RequestGameplayTag(FName("Event.Death"));
const FGameplayTag FGASTag::Event_Respawn = FGameplayTag::RequestGameplayTag(FName("Event.Respawn"));

const FGameplayTag FGASTag::Input_Ability_Shoot = FGameplayTag::RequestGameplayTag(FName("Input.Ability.Shoot"));
const FGameplayTag FGASTag::Input_Ability_Aim = FGameplayTag::RequestGameplayTag(FName("Input.Ability.Aim"));