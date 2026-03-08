#include "GameLoadingScreenManager.h"
#include "ResourceLoadFunctionLibrary.h"
#include "CommonLoadingScreenSettings.h"

void UGameLoadingScreenManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Collection.InitializeDependency<UResourceLoadManager>();
	Super::Initialize(Collection);

	const UCommonLoadingScreenSettings* Settings = GetDefault<UCommonLoadingScreenSettings>();
	UResourceLoadFunctionLibrary::RequestAsyncLoad(Settings->LoadingScreenWidget, this);
}

void UGameLoadingScreenManager::Deinitialize()
{
	Super::Deinitialize();
}