// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Widgets/EnumComboBox.h"

#include "CommonTextBlock.h"
#include "Components/ComboBoxString.h"
#include "UI/Style/EnumComboboxStyle.h"

void UEnumComboBox::SetEnum(UEnum* InEnum)
{
	CurrentEnum = InEnum;
	Rebuild();
}

void UEnumComboBox::SetStyle(TSubclassOf<UEnumComboBoxStyle> InStyle)
{
	Style = InStyle;
	ApplyStyle();
}

bool UEnumComboBox::SetSelectedValue(int64 Value, bool bBroadcast)
{
	const int32 Index = OptionValues.IndexOfByKey(Value);
	if (!EnumComboBox_ComboBox || Index == INDEX_NONE)
	{
		return false;
	}

	{
		const TGuardValue<bool> Guard(bSuppressBroadcast, true);
		EnumComboBox_ComboBox->SetSelectedIndex(Index);
	}

	if (bBroadcast)
	{
		OnValueChanged.Broadcast(Value, GetSelectedDisplayName());
	}
	return true;
}

int64 UEnumComboBox::GetSelectedValue() const
{
	const int32 Index = EnumComboBox_ComboBox ? EnumComboBox_ComboBox->GetSelectedIndex() : INDEX_NONE;
	return OptionValues.IsValidIndex(Index) ? OptionValues[Index] : INDEX_NONE;
}

bool UEnumComboBox::HasSelection() const
{
	return EnumComboBox_ComboBox && OptionValues.IsValidIndex(EnumComboBox_ComboBox->GetSelectedIndex());
}


FText UEnumComboBox::GetSelectedDisplayName() const
{
	return EnumComboBox_ComboBox ? FText::FromString(EnumComboBox_ComboBox->GetSelectedOption()) : FText::GetEmpty();
}

void UEnumComboBox::NativeOnInitialized()
{
	Super::NativeOnInitialized();

	if (EnumComboBox_ComboBox)
	{
		EnumComboBox_ComboBox->OnSelectionChanged.AddDynamic(this, &UEnumComboBox::InternalSelectionChanged);
	}
	
	ApplyStyle();
}

void UEnumComboBox::NativePreConstruct()
{
	Super::NativePreConstruct();

	// In the Designer, always refresh. At runtime, only if nobody called SetEnum before construction.
	if (IsDesignTime() || !CurrentEnum)
	{
		SetEnum(ResolveConfiguredEnum());
	}
}

void UEnumComboBox::SynchronizeProperties()
{
	Super::SynchronizeProperties();
	ApplyStyle();
}

TArray<FString> UEnumComboBox::GetEnumNameOptions()
{
	TArray<FString> Names;
#if WITH_METADATA
	// Only used by the details panel dropdown: metadata doesn't exist in game builds.
	for (TObjectIterator<UEnum> It; It; ++It)
	{
		const UEnum* Enum = *It;
		if (Enum->GetBoolMetaData(TEXT("BlueprintType")))
		{
			Names.Add(Enum->GetName());
		}
	}
	Names.Sort();
#endif
	return Names;
}

void UEnumComboBox::ApplyStyle()
{
	if (!EnumComboBox_ComboBox || !Style)
	{
		return;
	}

	const UEnumComboBoxStyle* S = GetDefault<UEnumComboBoxStyle>(Style);
	bool bNeedsRebuild = false;
	
	
	FTableRowStyle ItemStyle = S->ItemStyle;

	if (S->TextStyle)
	{
		const UCommonTextStyle* TextStyleCDO = GetDefault<UCommonTextStyle>(S->TextStyle);

		FSlateFontInfo FontInfo;
		TextStyleCDO->GetFont(FontInfo);
		
		if (FontInfo.HasValidFont() && EnumComboBox_ComboBox->Font != FontInfo)
		{
			EnumComboBox_ComboBox->Font = FontInfo;
			bNeedsRebuild = true;
		}
		
		FLinearColor Color;
		TextStyleCDO->GetColor(Color);
		const FSlateColor SlateColor(Color);
		
		ItemStyle.SetTextColor(SlateColor);
		ItemStyle.SetSelectedTextColor(SlateColor);
	}
	
	if (EnumComboBox_ComboBox->ForegroundColor != ItemStyle.TextColor)
	{
		EnumComboBox_ComboBox->ForegroundColor = ItemStyle.TextColor;
		bNeedsRebuild = true;
	}
	
	EnumComboBox_ComboBox->SetContentPadding(S->ContentPadding);
	EnumComboBox_ComboBox->SetItemStyle(ItemStyle);
	EnumComboBox_ComboBox->SetWidgetStyle(S->ComboBoxStyle);
	EnumComboBox_ComboBox->SetHasDownArrow(S->bHasDownArrow);
	EnumComboBox_ComboBox->SetMaxListHeight(S->MaxListHeight);
	if (bNeedsRebuild)
	{
		Rebuild();
	}
}

UEnum* UEnumComboBox::ResolveConfiguredEnum() const
{
	if (!EnumAsset.IsNull())
	{
		return EnumAsset.LoadSynchronous();
	}

	if (!EnumName.IsEmpty())
	{
		return FindFirstObject<UEnum>(*EnumName, EFindFirstObjectOptions::NativeFirst);
	}

	return nullptr;
}

void UEnumComboBox::RefreshSelectedContent()
{
	if (!EnumComboBox_ComboBox)
	{
		return;
	}

	const int32 Index = EnumComboBox_ComboBox->GetSelectedIndex();
	if (Index == INDEX_NONE)
	{
		return;
	}

	const TGuardValue<bool> Guard(bSuppressBroadcast, true);
	EnumComboBox_ComboBox->SetSelectedIndex(Index);
}

void UEnumComboBox::Rebuild()
{
	OptionValues.Reset();

	if (!EnumComboBox_ComboBox)
	{
		return;
	}

	const TGuardValue<bool> Guard(bSuppressBroadcast, true);
	EnumComboBox_ComboBox->ClearOptions();

	if (!CurrentEnum)
	{
		return;
	}

	// NumEnums() - 1 skips the auto-generated _MAX entry.
	const int32 Count = CurrentEnum->NumEnums() - 1;
	for (int32 i = 0; i < Count; ++i)
	{
#if WITH_METADATA
		// UMETA(Hidden) is editor-only data: in game builds every entry is shown.
		if (CurrentEnum->HasMetaData(TEXT("Hidden"), i))
		{
			continue;
		}
#endif
		EnumComboBox_ComboBox->AddOption(CurrentEnum->GetDisplayNameTextByIndex(i).ToString());
		OptionValues.Add(CurrentEnum->GetValueByIndex(i));
	}

	if (!OptionValues.IsEmpty())
	{
		EnumComboBox_ComboBox->SetSelectedIndex(0);
	}
}

void UEnumComboBox::InternalSelectionChanged(FString SelectedItem, ESelectInfo::Type SelectionType)
{
	if (bSuppressBroadcast || !EnumComboBox_ComboBox)
	{
		return;
	}

	const int32 Index = EnumComboBox_ComboBox->FindOptionIndex(SelectedItem);
	if (OptionValues.IsValidIndex(Index))
	{
		OnValueChanged.Broadcast(OptionValues[Index], FText::FromString(SelectedItem));
	}
}
