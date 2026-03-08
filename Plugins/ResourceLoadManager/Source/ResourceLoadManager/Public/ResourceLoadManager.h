#pragma once

#include "CoreMinimal.h"
#include "ResourceHandle.h"
#include "Subsystems/GameInstanceSubsystem.h"
#include "Engine/StreamableManager.h"
#include "UObject/SoftObjectPath.h"
#include "ResourceLoadManager.generated.h"

UCLASS()
class RESOURCELOADMANAGER_API UResourceLoadManager : public UGameInstanceSubsystem, public FUObjectArray::FUObjectDeleteListener
{
	GENERATED_BODY()

public:
	static UResourceLoadManager& Get(const UObject* WorldContextObject);
	
	TSharedPtr<FResourceHandle> RequestSyncLoad(const FSoftObjectPath& Path, const UObject* Requester);

	TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const FSoftObjectPath& Path,
		const UObject* Requester,
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority);

	template<typename T, typename UObjectType>
		TSharedPtr<FResourceHandle> RequestAsyncLoad(
		const FSoftObjectPath& Path,
		const UObjectType* Requester,
		void (UObjectType::*Func)(T*),
		TAsyncLoadPriority Priority = FStreamableManager::DefaultAsyncLoadPriority)
	{
		TSharedPtr<FResourceHandle> Handle = RequestAsyncLoad(Path, Requester, Priority);
		if (Handle.IsValid())
		{
			Handle->BindLoadCallback(Requester, Func);
		}
		return Handle;
	}

	void Release(const FSoftObjectPath& Path, const UObject* Requester);
	void ReleaseAll(const UObject* Requester);
private:
	void ReleaseAll(const UObjectBase* Requester);

protected:
	virtual void Initialize(FSubsystemCollectionBase& Collection) override;
	virtual void Deinitialize() override;

private:
	friend class FResourceHandle;

	TMap<FSoftObjectPath, TSharedPtr<FResourceHandle>> ResourceMap;
	TMap<const UObjectBase*, TArray<FSoftObjectPath>> ResourceRequesters;

	virtual void NotifyUObjectDeleted(const class UObjectBase *Object, int32 Index) override;
	virtual void OnUObjectArrayShutdown() override;
};