#include "ResourceLoadManager.h"
#include "ResourceHandle.h"
#include "Engine/AssetManager.h"

void UResourceLoadManager::Initialize(FSubsystemCollectionBase& Collection)
{
	Super::Initialize(Collection);
	GUObjectArray.AddUObjectDeleteListener(this);
}

void UResourceLoadManager::Deinitialize()
{
	ResourceMap.Empty();
	ResourceRequesters.Empty();
	GUObjectArray.RemoveUObjectDeleteListener(this);
	Super::Deinitialize();
}

bool CheckSoftObjectPathValid(const FSoftObjectPath& Path)
{
	if (!Path.IsValid())
	{
		UE_LOG(LogTemp, Warning, TEXT("Failed to load resource: %s"), *Path.ToString());
		return false;
	}
	return true;
}

UResourceLoadManager& UResourceLoadManager::Get(const UObject* WorldContextObject)
{
	UWorld* World = GEngine->GetWorldFromContextObject(WorldContextObject, EGetWorldErrorMode::Assert);
	check(World);
	UResourceLoadManager* Manager = UGameInstance::GetSubsystem<UResourceLoadManager>(World->GetGameInstance());
	check(Manager);
	return *Manager;
}

TSharedPtr<FResourceHandle> UResourceLoadManager::RequestSyncLoad(const FSoftObjectPath& Path, const UObject* Requester)
{
	check(Requester)
	if (!Requester) return nullptr;
	if (!CheckSoftObjectPathValid(Path)) return nullptr;

	TSharedPtr<FResourceHandle> Handle;
	if (ResourceMap.Contains(Path))
	{
		Handle = ResourceMap[Path];
		Handle->SynchronizeGet();
	}
	else
	{
		Handle = MakeShared<FResourceHandle>();
		Handle->ResourcePath = Path;
		Handle->Owner = this;

		UAssetManager::GetStreamableManager().RequestSyncLoad(Path);
		Handle->LoadedObject.Reset(Path.ResolveObject());

		ResourceMap.Add(Path, Handle);
	}

	Handle->Requesters.Add(Requester);

	auto& RequesterPathArray = ResourceRequesters.FindOrAdd(Requester);
	RequesterPathArray.AddUnique(Path);

	return Handle;
}

TSharedPtr<FResourceHandle> UResourceLoadManager::RequestAsyncLoad(const FSoftObjectPath& Path, const UObject* Requester, TAsyncLoadPriority Priority)
{
	check(Requester)
	if (!Requester) return nullptr;
	if (!CheckSoftObjectPathValid(Path)) return nullptr;

	TSharedPtr<FResourceHandle> Handle;
	
	if (ResourceMap.Contains(Path))
	{
		Handle = ResourceMap[Path];
	}
	else
	{
		Handle = MakeShared<FResourceHandle>();
		Handle->ResourcePath = Path;
		Handle->Owner = this;
		ResourceMap.Add(Path, Handle);
		
		TWeakPtr<FResourceHandle> WeakHandle = Handle;
		Handle->LoadHandle = UAssetManager::GetStreamableManager().RequestAsyncLoad(
		Path,
		FStreamableDelegate::CreateLambda([WeakHandle]() {
			if (WeakHandle.IsValid())
			{
				if (const TSharedPtr<FResourceHandle> HandlePinned = WeakHandle.Pin(); HandlePinned.IsValid())
				{
					HandlePinned->OnResourceLoaded();
				}
			}
		}),
		Priority);
	}

	Handle->Requesters.Add(Requester);

	auto& RequesterPathArray = ResourceRequesters.FindOrAdd(Requester);
	RequesterPathArray.AddUnique(Path);

	return Handle;
}

void UResourceLoadManager::Release(const FSoftObjectPath& Path, const UObject* Requester)
{
	if (TArray<FSoftObjectPath>* Paths = ResourceRequesters.Find(Requester))
	{
		if ((*Paths).Remove(Path))
		{
			if ((*Paths).IsEmpty())
			{
				ResourceRequesters.Remove(Requester);
			}
			if (const TSharedPtr<FResourceHandle>* HandlePtr = ResourceMap.Find(Path))
			{
				(*HandlePtr)->ReleaseBy(Requester);
			}
		}
	}
}

void UResourceLoadManager::ReleaseAll(const UObject* Requester)
{
	ReleaseAll(static_cast<const UObjectBase*>(Requester));
}

void UResourceLoadManager::ReleaseAll(const UObjectBase* Requester)
{
	if (TArray<FSoftObjectPath>* Paths = ResourceRequesters.Find(Requester))
	{
		for (auto& Path : *Paths)
		{
			if (const auto* Handle = ResourceMap.Find(Path))
			{
				(*Handle)->ReleaseBy(Requester);
			}
		}
		ResourceRequesters.Remove(Requester);
	}
}

void UResourceLoadManager::NotifyUObjectDeleted(const UObjectBase* Object, int32 Index)
{
	ReleaseAll(Object);
}

void UResourceLoadManager::OnUObjectArrayShutdown()
{
	GUObjectArray.RemoveUObjectDeleteListener(this);
}
