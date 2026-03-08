// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagContainer.h"
#include "Gameplay/GameInstances/SaveGame/SaveGameMessage.h"
#include "GameUIMessage.h"
#include "Global/GlobalMessageEvents.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "GameUISubsystem.generated.h"

/**
 * 
 */

// Blueprint 可用枚举
UENUM(BlueprintType)
enum class EGameUIType : uint8
{
	MainMenu      UMETA(DisplayName = "主菜单"),
	ESC           UMETA(DisplayName = "Esc菜单"),
	MainProgress  UMETA(DisplayName = "重要进度UI"),
	Guide         UMETA(DisplayName = "指引UI"),
	HealthBar     UMETA(DisplayName = "血条"),
	BossHealthBar UMETA(DisplayName = "Boss血条"),
	Settings      UMETA(DisplayName = "设置"),
	File		  UMETA(DisplayName = "文件"),
	FrontPoint	  UMETA(DisplayName = "准星"),
};

USTRUCT()
struct FUserWidgetInfo
{
	GENERATED_BODY()
	
	UPROPERTY()
	UUserWidget* Widget;

	UPROPERTY()
	bool bIsEnabled = false;
};

USTRUCT()
struct FUIMainProgressInfo
{
	GENERATED_BODY()

	UPROPERTY()
	USoundBase* MainProgressSoundEffect;
};

USTRUCT()
struct FUIMutualExclusionList
{
	GENERATED_BODY()
	
	UPROPERTY()
	TArray<EGameUIType> UIMutualExclusionList;

	FUIMutualExclusionList() = default;
	FUIMutualExclusionList(TArray<EGameUIType> InMutualExclusionList) : UIMutualExclusionList(InMutualExclusionList) {}
};

UCLASS()
class GAMEPLAY_API UGameUISubsystem : public UGameInstanceSubsystem
{
	GENERATED_BODY()
	
	UPROPERTY(Transient)
	TMap<EGameUIType, FUserWidgetInfo> WidgetMap;
	UPROPERTY(Transient)
	TMap<EGameUIType, FUIMutualExclusionList> UIMutualExclusionMap;

	UPROPERTY(Transient)
	FUIMainProgressInfo UIMainProgressInfo;
	UPROPERTY(Transient)
	FTimerHandle UIMainProgressHiddenTimer;
	
public:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

	UFUNCTION(BlueprintCallable)
	void SetUIEnabled(EGameUIType UIType, bool bIsEnabled);

	UFUNCTION(BlueprintCallable)
	void ShowMainProgressUI(const FString Text, float Time);

	UFUNCTION(BlueprintCallable)
	void UpdateGuidUIText(const FString Text);

	UFUNCTION(BlueprintCallable)
	void ShowTextUI(const FString Title, const FString TextContent);
	
	static UGameUISubsystem& Get(const UObject* WorldContextObject);
	
	void ToggleEscMenu();

	UFUNCTION(BlueprintCallable)
	void UpdateHealth(const int CurrentHealth, const int MaxHealth);

	UFUNCTION(BlueprintCallable)
	void UpdateBossHealth(const int CurrentHealth, const int MaxHealth);

private:
	void OnSetTargetUIEnabled(EGameUIType type, bool bIsEnabled, bool bIsPause);
	void DisableMutualExclusionUI(EGameUIType UIActiveType);
	void OnSetMainMenuEnabled(bool bIsEnabled);
	void OnSetEscMenuEnabled(bool bIsEnabled);
	
	void OnSetFrontPointUIEnabled(bool bIsEnabled);
	void OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld);
};

