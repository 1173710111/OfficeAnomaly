#include "MessageTestActor.h"
#include "NativeGameplayTags.h"
#include "GameFramework/GameplayMessageSubsystem.h"
#include "Kismet/GameplayStatics.h"

UE_DEFINE_GAMEPLAY_TAG_STATIC(TAG_Message, "Test.Message");

void AMessageTestActor::BeginPlay()
{
	Super::BeginPlay();
	UGameplayMessageSubsystem::Get(this).RegisterListener(TAG_Message, this, &ThisClass::Test);
}

AMessageTestActor::AMessageTestActor()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMessageTestActor::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	// UGameplayMessageSubsystem::Get(this).BroadcastMessage(TAG_Message, FEmptyMessage{});
	// TArray<AActor*> actors;
	// UGameplayStatics::GetAllActorsOfClass(this, ATestActor::StaticClass(), actors);
	// if (actors.Num() > 1)
	// 	Destroy();
}

void AMessageTestActor::Test(FGameplayTag Channel, const FEmptyPayload& Msg)
{
	UE_LOG(LogGameplayMessageSubsystem, Log, TEXT("ReceivedMessage (%s: %s)"), *GetFName().ToString(), *Channel.ToString());
}
