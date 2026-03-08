#pragma once
#include "GameFramework/GameUserSettings.h"
#include "Kismet/KismetSystemLibrary.h"
#include "SettingFunctionLibrary.generated.h"

UCLASS()
class USettingFunctionLibrary : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

	UFUNCTION(BlueprintPure)
	static bool IsRayTracingEnabled()
	{
		// 获取控制台变量 r.RayTracing.Enable 的当前值
		IConsoleVariable* RayTracingCVar = IConsoleManager::Get().FindConsoleVariable(TEXT("r.RayTracing.Enable"));
		if (RayTracingCVar)
		{
			// 获取其值并返回是否启用（1 表示启用，0 表示禁用）
			return RayTracingCVar->GetInt() == 1;
		}
		return false; // 默认返回禁用
	}

	UFUNCTION(BlueprintCallable)
	static void SetRayTracingEnabled(bool bIsEnabled)
	{
		const FString ConfigFile = FPaths::Combine(FPaths::ProjectConfigDir(), TEXT("Engine.ini"));
		const FString RenderSettings = TEXT("/Script/Engine.RendererSettings");
		GConfig->SetBool(*RenderSettings, TEXT("r.RayTracing"), bIsEnabled, ConfigFile);
		GConfig->SetBool(*RenderSettings, TEXT("r.RayTracing"), bIsEnabled, ConfigFile);
		GConfig->SetBool(*RenderSettings, TEXT("r.RayTracing.Enable"), bIsEnabled, ConfigFile);
		GConfig->SetBool(*RenderSettings, TEXT("r.RayTracing.EnableOnDemand"), bIsEnabled, ConfigFile);
		GConfig->Flush(false, ConfigFile);
	}

	UFUNCTION(BlueprintCallable)
	static void SetResolution(int X, int Y)
	{
		if (UGameUserSettings* UserSetting =GEngine->GetGameUserSettings())
		{
			TArray<FIntPoint> SupportedResolution;
			UKismetSystemLibrary::GetSupportedFullscreenResolutions(SupportedResolution);
			const FIntPoint NewResolution(FIntPoint(X, Y));
			if (SupportedResolution.Contains(NewResolution))
			{
				UserSetting->SetScreenResolution(FIntPoint(X, Y));
				UserSetting->ApplyResolutionSettings(true);
				UserSetting->ApplySettings(true);
			}
		}
	}

	UFUNCTION(BlueprintCallable)
	static bool GetSupportedResolution(TArray<FIntPoint>& OutResolution)
	{
		return UKismetSystemLibrary::GetSupportedFullscreenResolutions(OutResolution);
	}

	UFUNCTION(BlueprintCallable)
	static void SetFullScreen(EWindowMode::Type WindowMode)
	{
		if (UGameUserSettings* UserSetting =GEngine->GetGameUserSettings())
		{
			UserSetting->SetFullscreenMode(WindowMode);
			UserSetting->ApplySettings(true);
		}
	}
};