#pragma once

#include "ResourceLoadManager.h"
#include "ResourceHandle.h"
#include "Engine/AssetManager.h"
#include "ResourceLoadFunctionLibrary.generated.h"

UCLASS(MinimalAPI)
class UResourceLoadFunctionLibrary final : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()

public:
#pragma region SyncLoad
#pragma region SyncLoad_ByPath
	static TSharedPtr<FResourceHandle> RequestSyncLoad(const FSoftObjectPath& Path, const UObject* Requester)
	{
		return UResourceLoadManager::Get(Requester).RequestSyncLoad(Path, Requester);
	}

	template<typename T>
	static T* RequestSyncLoad(const FSoftObjectPath& Path, const UObject* Requester)
	{
		const TSharedPtr<FResourceHandle> Handle = RequestSyncLoad(Path, Requester);
		return Cast<T>(Handle->Get());
	}

	template<typename T>
	static T* RequestSyncLoad(const FSoftObjectPath& Path, const UObject* Requester, TSharedPtr<FResourceHandle>& Handle)
	{
		Handle = RequestSyncLoad(Path, Requester);
		return Cast<T>(Handle->Get());
	}
#pragma endregion SyncLoad_ByPath

#pragma region SyncLoad_BySoftPtr
	template<typename T>
	static TSharedPtr<FResourceHandle> RequestSyncLoad(const TSoftObjectPtr<T>& SoftObject, const UObject* Requester)
	{
		return RequestSyncLoad(SoftObject.ToSoftObjectPath(), Requester);
	}

	template<typename T>
	static T* RequestSyncLoad(const TSoftObjectPtr<T>& SoftObject, const UObject* Requester)
	{
		const TSharedPtr<FResourceHandle> Handle = RequestSyncLoad(SoftObject, Requester);
		return Cast<T>(Handle->Get());
	}

	template<typename T>
	static T* RequestSyncLoad(const TSoftObjectPtr<T>& SoftObject, const UObject* Requester, TSharedPtr<FResourceHandle>& Handle)
	{
		Handle = RequestSyncLoad(SoftObject, Requester);
		return Cast<T>(Handle->Get());
	}
#pragma endregion SyncLoad_BySoftPtr

#pragma region SyncLoad_ByAssetId
	static TSharedPtr<FResourceHandle> RequestSyncLoad(const FPrimaryAssetId& AssetId, const UObject* Requester)
	{
		return RequestSyncLoad(UAssetManager::Get().GetPrimaryAssetPath(AssetId), Requester);
	}

	template<typename T>
	static T* RequestSyncLoad(const FPrimaryAssetId& AssetId, const UObject* Requester)
	{
		const TSharedPtr<FResourceHandle> Handle = RequestSyncLoad(AssetId, Requester);
		return Cast<T>(Handle->Get());
	}

	template<typename T>
	static T* RequestSyncLoad(const FPrimaryAssetId& AssetId, const UObject* Requester, TSharedPtr<FResourceHandle>& Handle)
	{
		Handle = RequestSyncLoad(AssetId, Requester);
		return Cast<T>(Handle->Get());
	}
#pragma endregion SyncLoad_ByAssetId
#pragma endregion SyncLoad

#pragma region AsyncLoad
#pragma region AsyncLoad_ByPath
	static TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const FSoftObjectPath& Path,
		const UObject* Requester,
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority)
	{
		return UResourceLoadManager::Get(Requester).RequestAsyncLoad(Path, Requester, Priority);
	}

	template<typename T, typename UObjectType>
	static TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const FSoftObjectPath& Path,
		const UObjectType* Requester,
		void (UObjectType::*Func)(T*),
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority)
	{
		return GetResourceLoadManager(Requester)->RequestAsyncLoad(Path, Requester, Func, Priority);
	}
#pragma endregion AsyncLoad_ByPath

#pragma region SyncLoad_BySoftPtr
	template<typename T>
	static TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const TSoftObjectPtr<T>& SoftObject,
		const UObject* Requester,
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority)
	{
		return RequestAsyncLoad(SoftObject.ToSoftObjectPath(), Requester, Priority);
	}

	template<typename T, typename UObjectType>
	static TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const TSoftObjectPtr<T>& SoftObject,
		const UObjectType* Requester,
		void (UObjectType::*Func)(T*),
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority)
	{
		return RequestAsyncLoad(SoftObject.ToSoftObjectPath(), Requester, Func, Priority);
	}
#pragma endregion SyncLoad_BySoftPtr

#pragma region SyncLoad_ByAssetId
	static TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const FPrimaryAssetId& AssetId,
		const UObject* Requester,
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority)
	{
		return RequestAsyncLoad(UAssetManager::Get().GetPrimaryAssetPath(AssetId), Requester, Priority);
	}

	template<typename T, typename UObjectType>
	static TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const FPrimaryAssetId& AssetId,
		const UObjectType* Requester,
		void (UObjectType::*Func)(T*),
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority)
	{
		return RequestAsyncLoad(UAssetManager::Get().GetPrimaryAssetPath(AssetId), Requester, Func, Priority);
	}
#pragma endregion SyncLoad_ByAssetId
#pragma endregion AsyncLoad

	static void Release(const FSoftObjectPath& Path, const UObject* Requester)
	{
		return UResourceLoadManager::Get(Requester).Release(Path, Requester);
	}

	static void ReleaseAll(const UObject* Requester)
	{
		return UResourceLoadManager::Get(Requester).ReleaseAll(Requester);
	}
};