// Fill out your copyright notice in the Description page of Project Settings.


#include "GameUISubsystem.h"
#include "GameUISettings.h"
#include "ResourceLoadManager.h"
#include "Blueprint/UserWidget.h"
#include "Blueprint/WidgetTree.h"
#include "Components/ProgressBar.h"
#include "Components/TextBlock.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Global/GlobalMessageEvents.h"
#include "Kismet/GameplayStatics.h"
#include "Math/UnitConversion.h"
#include "Windows/WindowsApplication.h"


void UGameUISubsystem::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);

	auto& ResourceLoadManager = UResourceLoadManager::Get(this);
	const UGameUISettings* Settings = GetDefault<UGameUISettings>();
	TSubclassOf<UUserWidget> MainMenuWidgetClass = Settings->GameMainMenuWidget.TryLoadClass<UUserWidget>();
	TSubclassOf<UUserWidget> ESCMenuWidgetClass = Settings->GamePauseMenuWidget.TryLoadClass<UUserWidget>();
	TSubclassOf<UUserWidget> MainProgressWidgetClass = Settings->MainProgressWidget.TryLoadClass<UUserWidget>();
	UIMainProgressInfo = FUIMainProgressInfo {
		.MainProgressSoundEffect = ResourceLoadManager.RequestSyncLoad(Settings->MainProgressConfig.MainProgressSoundEffect, this)->SynchronizeGet<USoundBase>()
	};
	TSubclassOf<UUserWidget> TaskGuideWidgetClass = Settings->TaskGuideWidget.TryLoadClass<UUserWidget>();
	TSubclassOf<UUserWidget> HealthWidgetClass = Settings->HealthBarWidget.TryLoadClass<UUserWidget>();
	TSubclassOf<UUserWidget> BossHealthWidgetClass = Settings->BossHealthBarWidget.TryLoadClass<UUserWidget>();
	TSubclassOf<UUserWidget> SettingsWidgetClass = Settings->SettingsWidget.TryLoadClass<UUserWidget>();
	TSubclassOf<UUserWidget> FileWidgetClass = Settings->FileWidget.TryLoadClass<UUserWidget>();
	TSubclassOf<UUserWidget> FrontPointWidgetClass = Settings->FrontPointWidget.TryLoadClass<UUserWidget>();

	UUserWidget* MainMenuWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *MainMenuWidgetClass, NAME_None);
	UUserWidget* ESCMenuWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *ESCMenuWidgetClass, NAME_None);
	UUserWidget* MainProgressWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *MainProgressWidgetClass, NAME_None);
	UUserWidget* TaskGuideWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *TaskGuideWidgetClass, NAME_None);
	UUserWidget* HealthWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *HealthWidgetClass, NAME_None);
	UUserWidget* BossHealthWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *BossHealthWidgetClass, NAME_None);
	UUserWidget* SettingsWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *SettingsWidgetClass, NAME_None);
	UUserWidget* FileWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *FileWidgetClass, NAME_None);
	UUserWidget* FrontPointWidget = UUserWidget::CreateWidgetInstance(*GetGameInstance(), *FrontPointWidgetClass, NAME_None);
	
	WidgetMap.Empty();
	WidgetMap.Add(EGameUIType::MainMenu, FUserWidgetInfo{.Widget = MainMenuWidget});
	WidgetMap.Add(EGameUIType::ESC, FUserWidgetInfo{.Widget = ESCMenuWidget});
	WidgetMap.Add(EGameUIType::MainProgress, FUserWidgetInfo{.Widget = MainProgressWidget});
	WidgetMap.Add(EGameUIType::Guide, FUserWidgetInfo{.Widget = TaskGuideWidget});
	WidgetMap.Add(EGameUIType::HealthBar, FUserWidgetInfo{.Widget = HealthWidget});
	WidgetMap.Add(EGameUIType::BossHealthBar, FUserWidgetInfo{.Widget = BossHealthWidget});
	WidgetMap.Add(EGameUIType::Settings, FUserWidgetInfo{.Widget = SettingsWidget});
	WidgetMap.Add(EGameUIType::File, FUserWidgetInfo{.Widget = FileWidget});
	WidgetMap.Add(EGameUIType::FrontPoint, FUserWidgetInfo{.Widget = FrontPointWidget});

	UGameplayMessageSubsystem::Get(this).RegisterListener(MSG_ResetWorld, this, &ThisClass::OnResetWorld);

	UIMutualExclusionMap.Add(EGameUIType::MainMenu, TArray{EGameUIType::Guide, EGameUIType::ESC, EGameUIType::MainProgress, EGameUIType::HealthBar, EGameUIType::BossHealthBar, EGameUIType::File, EGameUIType::FrontPoint});
	UIMutualExclusionMap.Add(EGameUIType::ESC, TArray{EGameUIType::MainMenu});
}

void UGameUISubsystem::Deinitialize()
{
	Super::Deinitialize();
}

void UGameUISubsystem::SetUIEnabled(EGameUIType UIType, bool bIsEnabled)
{
	switch (UIType)
	{
	case EGameUIType::MainMenu:
		OnSetMainMenuEnabled(bIsEnabled);
		break;

	case EGameUIType::ESC:
		OnSetEscMenuEnabled(bIsEnabled);
		break;

	case EGameUIType::MainProgress:
		if (!bIsEnabled)
			ShowMainProgressUI(FString(), 0);
		break;

	case EGameUIType::Guide:
		if (!bIsEnabled)
			UpdateGuidUIText(FString());
		break;

	case EGameUIType::Settings:
		OnSetTargetUIEnabled(EGameUIType::Settings, bIsEnabled, true);
		break;

	case EGameUIType::File:
	case EGameUIType::HealthBar:
	case EGameUIType::BossHealthBar:
		OnSetTargetUIEnabled(UIType, bIsEnabled, false);
		break;

	case EGameUIType::FrontPoint:
		OnSetFrontPointUIEnabled(bIsEnabled);
		break;

	default:
		break;
	}
}

void UGameUISubsystem::ShowMainProgressUI(const FString Text, float Time)
{
	if (FUserWidgetInfo* UserWidgetInfo = WidgetMap.Find(EGameUIType::MainProgress); UserWidgetInfo && UserWidgetInfo->Widget)
	{
		if (UIMainProgressHiddenTimer.IsValid())
			GetWorld()->GetTimerManager().ClearTimer(UIMainProgressHiddenTimer);
		
		UUserWidget* UserWidget = UserWidgetInfo->Widget;
		// 修改文字
		if (UWidget* FoundWidget = UserWidget->WidgetTree->FindWidget(FName("TaskText")))
		{
			if (!Text.IsEmpty())
			{
				if (UTextBlock* ScoreText = Cast<UTextBlock>(FoundWidget))
				{
					ScoreText->SetText(FText::FromString(Text));
				}
				
				// 显示
				UserWidget->AddToViewport();
				//设置定时器
				GetWorld()->GetTimerManager().SetTimer(
					UIMainProgressHiddenTimer,
					[UserWidget, Time]()
					{
						if (UserWidget && UserWidget->IsInViewport())
						{
							UserWidget->RemoveFromParent();
							//UE_LOG(LogTemp, Warning, TEXT("Widget auto removed after %f seconds."), Time);
						}
					},
					Time,
					false);

				if (UIMainProgressInfo.MainProgressSoundEffect)
				{
					UGameplayStatics::PlaySound2D(this, UIMainProgressInfo.MainProgressSoundEffect);
				}
			}
			else
			{
				if (UserWidget->IsInViewport())
					UserWidget->RemoveFromParent();
			}
		}
	}
}

void UGameUISubsystem::UpdateGuidUIText(const FString Text)
{
	if (FUserWidgetInfo* TargetWidgetInfo = WidgetMap.Find(EGameUIType::Guide); TargetWidgetInfo && TargetWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = TargetWidgetInfo->Widget;
		if (UserWidget->IsInViewport())
			UserWidget->RemoveFromParent();

		if (!Text.IsEmpty())
		{
			// 修改文字
			if (UWidget* FoundWidget = UserWidget->WidgetTree->FindWidget(FName("GuidText")))
			{
				if (UTextBlock* ScoreText = Cast<UTextBlock>(FoundWidget))
				{
					ScoreText->SetText(FText::FromString(Text));
				}
			}
			UserWidget->AddToViewport();
		}
	}	
}

void UGameUISubsystem::ShowTextUI(const FString Title, const FString TextContent)
{
	if (FUserWidgetInfo* UserWidgetInfo = WidgetMap.Find(EGameUIType::File); UserWidgetInfo && UserWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = UserWidgetInfo->Widget;
		// 修改文字
		UWidget* TitleWidget = UserWidget->WidgetTree->FindWidget(FName("Text_Title"));
		UWidget* ContentWidget = UserWidget->WidgetTree->FindWidget(FName("Text_Content"));
		if (TitleWidget && ContentWidget)
		{
			if (!Title.IsEmpty() && !TextContent.IsEmpty())
			{
				// 格式化文本
				const FText FormattedText = FText::Format(
			FText::FromString(TextContent),
					FText::FromString(TEXT("\n"))
				);
				
				if (UTextBlock* ScoreText = Cast<UTextBlock>(TitleWidget))
				{
					ScoreText->SetText(FText::FromString(Title));
				}
				if (UTextBlock* ScoreText = Cast<UTextBlock>(ContentWidget))
				{
					ScoreText->SetText(FormattedText);
				}
				if (!UserWidget->IsInViewport())
					UserWidget->AddToViewport();
			}else
			{
				if (UserWidget->IsInViewport())
					UserWidget->RemoveFromParent();
			}
		}
	}
}

UGameUISubsystem& UGameUISubsystem::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UGameUISubsystem* GameUISubsystem = UGameInstance::GetSubsystem<UGameUISubsystem>(World->GetGameInstance());
	check(GameUISubsystem);
	return *GameUISubsystem;
}

void UGameUISubsystem::ToggleEscMenu()
{
	if (FUserWidgetInfo* WidgetInfo = WidgetMap.Find(EGameUIType::ESC))
	{
		OnSetEscMenuEnabled(!WidgetInfo->bIsEnabled);
	}
}

void UGameUISubsystem::UpdateHealth(const int CurrentHealth, const int MaxHealth)
{
	// 计算血量百分比
	const float Percentage = static_cast<float>(CurrentHealth) / static_cast<float>(MaxHealth);
	if (FUserWidgetInfo* UserWidgetInfo = WidgetMap.Find(EGameUIType::HealthBar); UserWidgetInfo && UserWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = UserWidgetInfo->Widget;
		UWidget* HealthBarWidget = UserWidget->WidgetTree->FindWidget(FName("HealthBar"));
		if (UProgressBar* HealthBar = Cast<UProgressBar>(HealthBarWidget))
		{
			// 修改ProcessBar百分比
			HealthBar->SetPercent(Percentage);
		}
	}
}

void UGameUISubsystem::UpdateBossHealth(const int CurrentHealth, const int MaxHealth)
{
	// 计算血量百分比
	const float Percentage = static_cast<float>(CurrentHealth) / static_cast<float>(MaxHealth);
	if (FUserWidgetInfo* UserWidgetInfo = WidgetMap.Find(EGameUIType::BossHealthBar); UserWidgetInfo && UserWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = UserWidgetInfo->Widget;
		UWidget* HealthBarWidget = UserWidget->WidgetTree->FindWidget(FName("HealthBar"));
		if (UProgressBar* HealthBar = Cast<UProgressBar>(HealthBarWidget))
		{
			// 修改ProcessBar百分比
			HealthBar->SetPercent(Percentage);
		}
	}
}

void UGameUISubsystem::DisableMutualExclusionUI(EGameUIType UIActiveType)
{
	if (auto* ExclusionArray = UIMutualExclusionMap.Find(UIActiveType))
	{
		for (const EGameUIType UIType : ExclusionArray->UIMutualExclusionList)
		{
			SetUIEnabled(UIType, false);
		}
	}
}

void UGameUISubsystem::OnSetMainMenuEnabled(bool bIsEnabled)
{
	if (FUserWidgetInfo* TargetWidgetInfo = WidgetMap.Find(EGameUIType::MainMenu); TargetWidgetInfo && TargetWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = TargetWidgetInfo->Widget;
		if (bIsEnabled)
		{
			DisableMutualExclusionUI(EGameUIType::MainMenu);
			
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				PC->SetInputMode(FInputModeUIOnly());
				PC->bShowMouseCursor = true;
			}
			UserWidget->AddToViewport();
			TargetWidgetInfo->bIsEnabled = true;
		}
		else
		{
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				PC->SetInputMode(FInputModeGameOnly());
				PC->bShowMouseCursor = false;
			}
			UserWidget->RemoveFromParent();
			TargetWidgetInfo->bIsEnabled = false;
		}
	}
}

void UGameUISubsystem::OnSetEscMenuEnabled(bool bIsEnabled)
{
	if (FUserWidgetInfo* TargetWidgetInfo = WidgetMap.Find(EGameUIType::ESC); TargetWidgetInfo && TargetWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = TargetWidgetInfo->Widget;
		if (bIsEnabled)
		{
			DisableMutualExclusionUI(EGameUIType::ESC);
			
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				FInputModeGameAndUI InputMode;
				InputMode.SetWidgetToFocus(UserWidget->TakeWidget());
				PC->SetInputMode(InputMode);
				PC->bShowMouseCursor = true;
			}
			UGameplayStatics::SetGamePaused(this, true);
			UserWidget->AddToViewport();
			TargetWidgetInfo->bIsEnabled = true;
		}
		else
		{
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				PC->SetInputMode(FInputModeGameOnly());
				PC->bShowMouseCursor = false;
			}
			UGameplayStatics::SetGamePaused(this, false);
			UserWidget->RemoveFromParent();
			TargetWidgetInfo->bIsEnabled = false;
		}
	}
}

void UGameUISubsystem::OnSetTargetUIEnabled(EGameUIType type, bool bIsEnabled, bool bIsPause)
{
	if (FUserWidgetInfo* TargetWidgetInfo = WidgetMap.Find(type); TargetWidgetInfo && TargetWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = TargetWidgetInfo->Widget;
		if (bIsEnabled)
		{
			if (!UserWidget->IsInViewport())
				UserWidget->AddToViewport();
			TargetWidgetInfo->bIsEnabled = true;
			if (!bIsPause) return;
			// 如果需要暂停游戏
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				FInputModeGameAndUI InputMode;
				InputMode.SetWidgetToFocus(UserWidget->TakeWidget());
				PC->SetInputMode(InputMode);
				PC->bShowMouseCursor = true;
			}
			UGameplayStatics::SetGamePaused(this, true);
		}
		else
		{
			UserWidget->RemoveFromParent();
			TargetWidgetInfo->bIsEnabled = false;
			if (!bIsPause) return;
			// 如果需要暂停游戏
			if (APlayerController* PC = GetWorld()->GetFirstPlayerController())
			{
				PC->SetInputMode(FInputModeGameOnly());
				PC->bShowMouseCursor = false;
			}
			UGameplayStatics::SetGamePaused(this, false);
		}
	}
}

void UGameUISubsystem::OnSetFrontPointUIEnabled(bool bIsEnabled)
{
	if (FUserWidgetInfo* TargetWidgetInfo = WidgetMap.Find(EGameUIType::FrontPoint); TargetWidgetInfo && TargetWidgetInfo->Widget)
	{
		UUserWidget* UserWidget = TargetWidgetInfo->Widget;
		if (bIsEnabled)
		{
			if (!UserWidget->IsInViewport())
				UserWidget->AddToViewport();
			TargetWidgetInfo->bIsEnabled = true;
		}
		else
		{
			UserWidget->RemoveFromParent();
			TargetWidgetInfo->bIsEnabled = false;
		}
	}
}

void UGameUISubsystem::OnResetWorld(FGameplayTag Channel, const FMsgResetWorld& MsgResetWorld)
{
	ShowMainProgressUI(FString(), 0);
}
