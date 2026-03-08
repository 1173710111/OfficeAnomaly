#pragma once

#include "GameFramework/Character.h"
#include "InputMappingContext.h"
#include "UnitCharacterBase.generated.h"

/*
 * 所有游戏单位使用的Character基类，方便后续在最上层做逻辑修改
 */
UCLASS(Abstract)
class AUnitCharacterBase : public ACharacter
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = Input)
	UInputMappingContext* InputMappingContext;
	
	virtual void SetupPlayerInputComponent(UInputComponent* PlayerInputComponent) override;
	virtual void UnPossessed() override;
};
