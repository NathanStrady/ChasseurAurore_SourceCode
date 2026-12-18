// Fill out your copyright notice in the Description page of Project Settings.



#include "UI/Style/EnumComboboxStyle.h"

UEnumComboBoxStyle::UEnumComboBoxStyle()
{
	if (!IsRunningDedicatedServer())
	{
		ComboBoxStyle = FCoreStyle::Get().GetWidgetStyle<FComboBoxStyle>("ComboBox");
		ItemStyle = FCoreStyle::Get().GetWidgetStyle<FTableRowStyle>("TableView.Row");
	}
}
