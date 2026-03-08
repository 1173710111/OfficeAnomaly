#include "AreaComponentBase.h"

DEFINE_LOG_CATEGORY(LogAreaComp);

void UAreaComponentBase::BeginPlay()
{
	Super::BeginPlay();
	
	Owner = Cast<AAreaBase>(GetOwner());
	if (Owner)
	{
		if (bShouldBindAreaEnabled)
		{
			Owner->Delegate_OnSetAreaEnabled.AddDynamic(this, &ThisClass::OnSetAreaEnabled);
			Owner->Delegate_OnSetAreaDisabled.AddDynamic(this, &ThisClass::OnSetAreaDisabled);
		}
		if (bShouldBindAreaOverlap)
		{
			Owner->Delegate_OnAreaBeginOverlap.AddDynamic(this, &ThisClass::OnAreaBeginOverlap);
			Owner->Delegate_OnAreaEndOverlap.AddDynamic(this, &ThisClass::OnAreaEndOverlap);
		}
		if (bShouldBindInnerAreaOverlap)
		{
			Owner->Delegate_OnInnerAreaBeginOverlap.AddDynamic(this, &ThisClass::OnInnerAreaBeginOverlap);
			Owner->Delegate_OnInnerAreaEndOverlap.AddDynamic(this, &ThisClass::OnInnerAreaEndOverlap);
		}
		if (bShouldBindOuterAreaOverlap)
		{
			Owner->Delegate_OnOuterAreaBeginOverlap.AddDynamic(this, &ThisClass::OnOuterAreaBeginOverlap);
			Owner->Delegate_OnOuterAreaEndOverlap.AddDynamic(this, &ThisClass::OnOuterAreaEndOverlap);
		}
	}
	else
	{
		UE_LOG(LogAreaComp, Error, TEXT("UAreaComponent %s: Owner is not AAreaBase."), *GetPathName());
	}
}

void UAreaComponentBase::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (Owner)
	{
		if (bShouldBindAreaEnabled)
		{
			Owner->Delegate_OnSetAreaEnabled.RemoveDynamic(this, &ThisClass::OnSetAreaEnabled);
			Owner->Delegate_OnSetAreaDisabled.RemoveDynamic(this, &ThisClass::OnSetAreaDisabled);
		}
		if (bShouldBindAreaOverlap)
		{
			Owner->Delegate_OnAreaBeginOverlap.RemoveDynamic(this, &ThisClass::OnAreaBeginOverlap);
			Owner->Delegate_OnAreaEndOverlap.RemoveDynamic(this, &ThisClass::OnAreaEndOverlap);
		}
		if (bShouldBindInnerAreaOverlap)
		{
			Owner->Delegate_OnInnerAreaBeginOverlap.RemoveDynamic(this, &ThisClass::OnInnerAreaBeginOverlap);
			Owner->Delegate_OnInnerAreaEndOverlap.RemoveDynamic(this, &ThisClass::OnInnerAreaEndOverlap);
		}
		if (bShouldBindOuterAreaOverlap)
		{
			Owner->Delegate_OnOuterAreaBeginOverlap.RemoveDynamic(this, &ThisClass::OnOuterAreaBeginOverlap);
			Owner->Delegate_OnOuterAreaEndOverlap.RemoveDynamic(this, &ThisClass::OnOuterAreaEndOverlap);
		}
	}
	
	Super::EndPlay(EndPlayReason);
}
