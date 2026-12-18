#include "UI/Widgets/SpinBox_Base.h"
#include "UI/Style/SpinBoxBaseStyle.h"

USpinBox_Base::USpinBox_Base(const FObjectInitializer& ObjectInitializer)
	: Super(ObjectInitializer)
{
	SpinBox_Style = FCoreStyle::Get().GetWidgetStyle<FSpinBoxStyle>("SpinBox");
}

void USpinBox_Base::NativePreConstruct()
{
	Super::NativePreConstruct();
	ApplyConfig();
}

const FSpinBoxStyle& USpinBox_Base::ResolveSpinBoxStyle() const
{
	if (SpinBox_StyleAsset)
	{
		return GetDefault<USpinBoxBaseStyle>(SpinBox_StyleAsset)->SpinBoxStyle;
	}
	return SpinBox_Style;
}

TSubclassOf<UCommonTextStyle> USpinBox_Base::ResolveTextStyle() const
{
	if (SpinBox_StyleAsset)
	{
		const USpinBoxBaseStyle* StyleAsset = GetDefault<USpinBoxBaseStyle>(SpinBox_StyleAsset);
		if (StyleAsset->TextStyle)
		{
			return StyleAsset->TextStyle;
		}
	}
	return SpinBox_TextStyle;
}

void USpinBox_Base::ApplyTextStyleToLabel(UCommonTextBlock* Label) const
{
	if (!Label)
	{
		return;
	}
	if (const TSubclassOf<UCommonTextStyle> TextStyleToUse = ResolveTextStyle())
	{
		Label->SetStyle(TextStyleToUse);
	}
}

void USpinBox_Base::DispatchValueChanged()
{
	if (!bIgnoreValueChanged && bNotificationsOpen)
	{
		NotifyValueChanged();
	}
}

void USpinBox_Base::DispatchValueCommitted(ETextCommit::Type CommitMethod)
{
	if (!bIgnoreValueChanged && bNotificationsOpen)
	{
		NotifyValueCommitted(CommitMethod);
	}
}

void USpinBox_Base::NativeConstruct()
{
	Super::NativeConstruct();
	bNotificationsOpen = true;
}

void USpinBox_Base::NativeDestruct()
{
	bNotificationsOpen = false;
	Super::NativeDestruct();
}

void USpinBox_Base::ApplyConfig()
{
	if (SpinBox_GlobalName_TextBlock)
	{
		SpinBox_GlobalName_TextBlock->SetText(SpinBox_GlobalName);
		ApplyTextStyleToLabel(SpinBox_GlobalName_TextBlock);
	}
}

void USpinBox_Base::ApplyConfigToSpinBox(USpinBox* SpinBox) const
{
	TGuardValue<bool> Guard(bIgnoreValueChanged, true); 
	if (!ensure(SpinBox))
	{
		return;
	}
	
	SpinBox->SetWidgetStyle(ResolveSpinBoxStyle());
	SpinBox->SetMinSliderValue(SpinBox_MinMaxSlider.X);
	SpinBox->SetMaxSliderValue(SpinBox_MinMaxSlider.Y);
	SpinBox->SetMinValue(SpinBox_MinMaxValue.X);
	SpinBox->SetMaxValue(SpinBox_MinMaxValue.Y);
	SpinBox->SetMinFractionalDigits(FMath::RoundToInt(SpinBox_MinMaxFractionalDigits.X));
	SpinBox->SetMaxFractionalDigits(FMath::RoundToInt(SpinBox_MinMaxFractionalDigits.Y));
	SpinBox->SetAlwaysUsesDeltaSnap(bSpinBox_AlwaysUsesDeltaSnap);
	SpinBox->SetDelta(SpinBox_Delta);
}


void USpinBox_Base::SetSliderMinMaxSlider(FVector2D NewSlider)
{
	SpinBox_MinMaxSlider = NewSlider;
	ApplyConfig();
}

void USpinBox_Base::SetSliderMinMaxValue(FVector2D NewValue)
{
	SpinBox_MinMaxValue = NewValue;
	ApplyConfig();
}

void USpinBox_Base::SetSliderMinMaxFractionalDigits(FVector2D NewDigits)
{
	SpinBox_MinMaxFractionalDigits = NewDigits;
	ApplyConfig();
}

void USpinBox_Base::SetAlwaysUsesDeltaSnap(bool bIsDeltaSnap)
{
	bSpinBox_AlwaysUsesDeltaSnap = bIsDeltaSnap;
	ApplyConfig();
}

void USpinBox_Base::SetDeltaSnap(float NewDelta)
{
	SpinBox_Delta = NewDelta;
	ApplyConfig();
}

void USpinBox_Base::SetSpinBoxStyle(const FSpinBoxStyle& NewStyle, bool bRebuildSlate)
{
	SpinBox_Style = NewStyle;
	ApplyConfig();
	if (bRebuildSlate)
	{
		ReleaseSlateResources(true);
	}
}

void USpinBox_Base::SetSpinBoxText(FText NewText)
{
	SpinBox_GlobalName = NewText;
	if (SpinBox_GlobalName_TextBlock)
	{
		SpinBox_GlobalName_TextBlock->SetText(NewText);
	}
}

void USpinBox_Base::SetSpinBoxTextStyle(TSubclassOf<UCommonTextStyle> NewStyle)
{
	SpinBox_TextStyle = NewStyle;
	ApplyConfig();
}

void USpinBox_Base::SetStyleAsset(const TSubclassOf<USpinBoxBaseStyle> NewStyle)
{
	SpinBox_StyleAsset = NewStyle;
	ApplyConfig();
}
