#include "UI/Widgets/VectorSpinBox_Base.h"

UVectorSpinBox_Base::UVectorSpinBox_Base(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
}

void UVectorSpinBox_Base::ForEachAxis(TFunctionRef<void(const FSpinBoxAxis&)> Func) const
{
	TArray<FSpinBoxAxis> Axes;
	CollectAxes(Axes);
	for (const FSpinBoxAxis& Axis : Axes)
	{
		Func(Axis);
	}
}

void UVectorSpinBox_Base::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	TArray<FSpinBoxAxis> Axes;
	CollectAxes(Axes);

	if (Axes.IsValidIndex(0) && Axes[0].SpinBox)
	{
		Axes[0].SpinBox->OnValueChanged.AddUniqueDynamic(this, &UVectorSpinBox_Base::HandleAxis0Changed);
		Axes[0].SpinBox->OnValueCommitted.AddUniqueDynamic(this, &UVectorSpinBox_Base::HandleAxis0Committed);
	}
	if (Axes.IsValidIndex(1) && Axes[1].SpinBox)
	{
		Axes[1].SpinBox->OnValueChanged.AddUniqueDynamic(this, &UVectorSpinBox_Base::HandleAxis1Changed);
		Axes[1].SpinBox->OnValueCommitted.AddUniqueDynamic(this, &UVectorSpinBox_Base::HandleAxis1Committed);
	}
	if (Axes.IsValidIndex(2) && Axes[2].SpinBox)
	{
		Axes[2].SpinBox->OnValueChanged.AddUniqueDynamic(this, &UVectorSpinBox_Base::HandleAxis2Changed);
		Axes[2].SpinBox->OnValueCommitted.AddUniqueDynamic(this, &UVectorSpinBox_Base::HandleAxis2Committed);
	}
}



void UVectorSpinBox_Base::ApplyConfig()
{
	Super::ApplyConfig();

	int32 Index = 0;
	ForEachAxis([this, &Index](const FSpinBoxAxis& Axis)
	{
		ApplyConfigToSpinBox(Axis.SpinBox);

		if (Axis.Label)
		{
			if (AxisNames.IsValidIndex(Index))
			{
			   Axis.Label->SetText(AxisNames[Index]);
			}
			ApplyTextStyleToLabel(Axis.Label);
		}
		++Index;
	});
}

float UVectorSpinBox_Base::GetAxisValue(int32 AxisIndex) const
{
	TArray<FSpinBoxAxis> Axes;
	CollectAxes(Axes);
	return (Axes.IsValidIndex(AxisIndex) && Axes[AxisIndex].SpinBox) ? Axes[AxisIndex].SpinBox->GetValue() : 0.f;
}

void UVectorSpinBox_Base::SetAxisValue(int32 AxisIndex, float NewValue)
{
	TArray<FSpinBoxAxis> Axes;
	CollectAxes(Axes);
	if (Axes.IsValidIndex(AxisIndex) && Axes[AxisIndex].SpinBox)
	{
		TGuardValue<bool> Guard(bIgnoreValueChanged, true);
		Axes[AxisIndex].SpinBox->SetValue(NewValue);
	}
}

void UVectorSpinBox_Base::SetAxisValueAndNotify(int32 AxisIndex, float NewValue)
{
	SetAxisValue(AxisIndex, NewValue);
	NotifyValueChanged();
}

void UVectorSpinBox_Base::SetAxisName(int32 AxisIndex, FText NewName)
{
	if (AxisIndex < 0)
	{
		return;
	}
	if (!AxisNames.IsValidIndex(AxisIndex))
	{
		AxisNames.SetNum(AxisIndex + 1);
	}
	AxisNames[AxisIndex] = NewName;
	ApplyConfig();
}
