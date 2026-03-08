#pragma once

#include "GSMProgressLogicGateInterface.generated.h"

UINTERFACE()
class UGSMProgressLogicGateInterface : public UInterface
{
	GENERATED_BODY()
};

class IGSMProgressLogicGateInterface
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category=ProgressLogicGateInterface)
	void OnProgressLogicGateEnabled();
	
	UFUNCTION(BlueprintCallable, BlueprintNativeEvent, Category=ProgressLogicGateInterface)
	void OnProgressLogicGateDisabled();
};