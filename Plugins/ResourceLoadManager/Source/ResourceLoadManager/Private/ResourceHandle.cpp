#include "ResourceHandle.h"
#include "ResourceLoadManager.h"

bool FResourceHandle::IsLoaded() const
{
	return LoadedObject.IsValid();
}

UObject* FResourceHandle::Get() const
{
	return LoadedObject.Get();
}

UObject* FResourceHandle::SynchronizeGet()
{
	if (LoadedObject.IsValid())
	{
		return LoadedObject.Get();
	}

	if (LoadHandle.IsValid())
	{
		LoadHandle->WaitUntilComplete();
		LoadedObject.Reset(LoadHandle->GetLoadedAsset());
		LoadHandle.Reset();
	}
	return LoadedObject.Get();
}

void FResourceHandle::ReleaseBy(const UObjectBase* Requester)
{
	Requesters.Remove(Requester);
	if (Requesters.Num() == 0)
	{
		InternalRelease();
	}
}

void FResourceHandle::InternalRelease()
{
	if (LoadHandle.IsValid())
	{
		LoadHandle->CancelHandle();
		LoadHandle.Reset();
	}

	LoadedObject = nullptr;

	if (Owner)
	{
		Owner->ResourceMap.Remove(ResourcePath);
	}
}

void FResourceHandle::OnResourceLoaded()
{
	LoadedObject.Reset(LoadHandle->GetLoadedAsset());
	LoadHandle.Reset();
	ExecuteLoadCallback();
}

void FResourceHandle::ExecuteLoadCallback()
{
	OnLoadedDelegate.Broadcast(LoadedObject.Get());
	OnLoadedDelegate.Clear();
} 
