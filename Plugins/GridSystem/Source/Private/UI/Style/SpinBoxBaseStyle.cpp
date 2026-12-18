// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Style/SpinBoxBaseStyle.h"

USpinBoxBaseStyle::USpinBoxBaseStyle()
{
	if (!IsRunningDedicatedServer())
	{
		SpinBoxStyle = FCoreStyle::Get().GetWidgetStyle<FSpinBoxStyle>("SpinBox");
	}
}
