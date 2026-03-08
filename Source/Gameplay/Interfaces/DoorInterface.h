#pragma once
#include "DoorInterface.generated.h"

UINTERFACE()
class UDoorInterface : public UInterface
{
	GENERATED_BODY()
};

class IDoorInterface
{
	GENERATED_BODY()

protected:
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OpenDoorFront();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void OpenDoorBack();
	
	UFUNCTION(BlueprintNativeEvent, BlueprintCallable)
	void CloseDoor();
};