#pragma once
#include "GameplayTagContainer.h"
#include "MessageTestActor.generated.h"

UCLASS()
class AMessageTestActor : public AActor
{
    GENERATED_BODY()

public:
    AMessageTestActor();
    virtual void Tick(float DeltaSeconds) override;
protected:
    virtual void BeginPlay() override;
private:
    void Test(FGameplayTag Channel, const FEmptyPayload& Msg);
};