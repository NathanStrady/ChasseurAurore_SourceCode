#include "UI/Widgets/SpinBox_WithName.h"

USpinBox_WithName::USpinBox_WithName(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

float USpinBox_WithName::GetValue() const
{
	return SpinBox ? SpinBox->GetValue() : SpinBox_Value;
}

void USpinBox_WithName::SetValue(float NewValue)
{
	SpinBox_Value = NewValue;
	if (SpinBox)
	{
		TGuardValue<bool> Guard(bIgnoreValueChanged, true);
		SpinBox->SetValue(NewValue);
	}
}

void USpinBox_WithName::SetValueAndNotify(float NewValue)
{
	SetValue(NewValue);
	NotifyValueChanged();
}

void USpinBox_WithName::ApplyConfig()
{
	Super::ApplyConfig();
	if (!SpinBox)
	{
		return;
	}
	ApplyConfigToSpinBox(SpinBox);
}

void USpinBox_WithName::NativeOnInitialized()
{
	Super::NativeOnInitialized();
	if (SpinBox)
	{
		SpinBox->OnValueChanged.AddUniqueDynamic(this, &USpinBox_WithName::HandleValueChanged);
		SpinBox->OnValueCommitted.AddUniqueDynamic(this, &USpinBox_WithName::HandleValueCommitted);
	}
}

void USpinBox_WithName::NativeConstruct()
{
	Super::NativeConstruct();
}


void USpinBox_WithName::NotifyValueChanged()
{
	SpinBox_Value = GetValue();
	OnValueChanged.Broadcast(SpinBox_Value);
}

void USpinBox_WithName::NotifyValueCommitted(ETextCommit::Type CommitMethod)
{
	SpinBox_Value = GetValue();
	OnValueCommitted.Broadcast(SpinBox_Value, CommitMethod);
}