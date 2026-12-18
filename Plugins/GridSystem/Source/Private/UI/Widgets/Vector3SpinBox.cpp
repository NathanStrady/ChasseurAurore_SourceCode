// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/Vector3SpinBox.h"

UVector3SpinBox::UVector3SpinBox(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	AxisNames = { INVTEXT("X"), INVTEXT("Y"), INVTEXT("Z") };
}

void UVector3SpinBox::CollectAxes(TArray<FSpinBoxAxis>& OutAxes) const
{
	OutAxes.Add({ TextBlock_X.Get(), SpinBox_X.Get() });
	OutAxes.Add({ TextBlock_Y.Get(), SpinBox_Y.Get() });
	OutAxes.Add({ TextBlock_Z.Get(), SpinBox_Z.Get() });
}

FVector UVector3SpinBox::GetValue() const
{
	return FVector(GetAxisValue(0), GetAxisValue(1), GetAxisValue(2));
}

void UVector3SpinBox::SetValue(FVector NewValue)
{
	Value = NewValue;
	SetAxisValue(0, NewValue.X);
	SetAxisValue(1, NewValue.Y);
	SetAxisValue(2, NewValue.Z);
}

void UVector3SpinBox::ApplyConfig()
{
	Super::ApplyConfig();
	SetValue(Value);
}

void UVector3SpinBox::NotifyValueChanged()
{
	Value = GetValue();
	OnValueChanged.Broadcast(Value);
}

void UVector3SpinBox::NotifyValueCommitted(ETextCommit::Type CommitMethod)
{
	Value = GetValue();
	OnValueCommitted.Broadcast(Value, CommitMethod);
}
