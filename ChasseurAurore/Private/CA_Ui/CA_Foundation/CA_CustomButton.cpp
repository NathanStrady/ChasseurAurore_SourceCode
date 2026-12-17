// Fill out your copyright notice in the Description page of Project Settings.

#include "ChasseurAurore/Public/CA_Ui/CA_Foundation/CA_CustomButton.h"

#include "CommonActionWidget.h"

void UCA_CustomButton::NativePreConstruct()
{
	Super::NativePreConstruct();
	
	UpdateButtonStyle();
	RefreshButtonText();
}

void UCA_CustomButton::UpdateInputActionWidget()
{
	Super::UpdateInputActionWidget();
	
	UpdateButtonStyle();
	RefreshButtonText();
}

void UCA_CustomButton::OnInputMethodChanged(ECommonInputType CurrentInputType)
{
	Super::OnInputMethodChanged(CurrentInputType);
	
	UpdateButtonStyle();
}

void UCA_CustomButton::NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnAddedToFocusPath(InFocusEvent);
}

void UCA_CustomButton::NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent)
{
	Super::NativeOnRemovedFromFocusPath(InFocusEvent);
}

void UCA_CustomButton::HandleFocusReceived()
{
	Super::HandleFocusReceived();
}

void UCA_CustomButton::HandleFocusLost()
{
	Super::HandleFocusLost();
}

void UCA_CustomButton::RefreshButtonText()
{
	if (bOverride_ButtonText || ButtonText.IsEmpty())
	{
		if (InputActionWidget)
		{
			const FText ActionDisplayText = InputActionWidget->GetDisplayText();	
			if (!ActionDisplayText.IsEmpty())
			{
				UpdateButtonText(ActionDisplayText);
				return;
			}
		}
	}
	
	UpdateButtonText(ButtonText);
}

void UCA_CustomButton::SetButtonText(const FText& Text)
{
	bOverride_ButtonText = Text.IsEmpty();
	ButtonText = Text;
	RefreshButtonText();
}
