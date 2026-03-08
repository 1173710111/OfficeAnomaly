#pragma once

#include "CoreMinimal.h"
#include "Engine/StreamableManager.h"

DECLARE_MULTICAST_DELEGATE_OneParam(FOnResourceLoadedMulticastDelegate, UObject*);

class UResourceLoadManager;

class RESOURCELOADMANAGER_API FResourceHandle : public TSharedFromThis<FResourceHandle>
{
public:
	bool IsLoaded() const;
	UObject* Get() const;
	template<typename T>
	T* Get() { return Cast<T>(Get()); }
	UObject* SynchronizeGet();
	template<typename T>
	T* SynchronizeGet() { return Cast<T>(SynchronizeGet()); }
	void ReleaseBy(const UObjectBase* Requester);

private:
	friend class UResourceLoadManager;

	FSoftObjectPath ResourcePath;
	TStrongObjectPtr<UObject> LoadedObject;
	TSet<const UObjectBase*> Requesters;
	TSharedPtr<FStreamableHandle> LoadHandle;
	UResourceLoadManager* Owner = nullptr;
	
	FOnResourceLoadedMulticastDelegate OnLoadedDelegate;

	void InternalRelease();
	void OnResourceLoaded();
	void ExecuteLoadCallback();
	template<typename T, typename UObjectType>
	void BindLoadCallback(UObjectType* Object, void (UObjectType::*Func)(T*))
	{
		OnLoadedDelegate.AddLambda([Object, Func](UObject* LoadedObj)
		{
			if (Object && IsValid(Object))
			{
				if (T* CastedObj = Cast<T>(LoadedObj))
				{
					(Object->*Func)(CastedObj);
				}
			}
		});
		
		if (IsLoaded())
		{
			ExecuteLoadCallback();
		}
	}
};