// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/Vector2SpinBox.h"

UVector2SpinBox::UVector2SpinBox(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	AxisNames = { INVTEXT("X"), INVTEXT("Y") };
}

void UVector2SpinBox::CollectAxes(TArray<FSpinBoxAxis>& OutAxes) const
{
	OutAxes.Add({ TextBlock_X.Get(), SpinBox_X.Get() });
	OutAxes.Add({ TextBlock_Y.Get(), SpinBox_Y.Get() });
}

FVector2D UVector2SpinBox::GetValue() const
{
	return FVector2D(GetAxisValue(0), GetAxisValue(1));
}

void UVector2SpinBox::SetValue(FVector2D NewValue)
{
	TGuardValue<bool> Guard(bIgnoreValueChanged, true);
	Value = NewValue;
	SetAxisValue(0, NewValue.X);
	SetAxisValue(1, NewValue.Y);
}

void UVector2SpinBox::ApplyConfig()
{
	Super::ApplyConfig();
	SetValue(Value);
}

void UVector2SpinBox::NotifyValueChanged()
{
	if (bIgnoreValueChanged)
	{
		return;
	}
	Value = GetValue();
	OnValueChanged.Broadcast(Value);
}

void UVector2SpinBox::NotifyValueCommitted(ETextCommit::Type CommitMethod)
{
	if (bIgnoreValueChanged)
	{
		return;
	}
	Value = GetValue();
	OnValueCommitted.Broadcast(Value, CommitMethod);
}
