// Fill out your copyright notice in the Description page of Project Settings.


#include "ChasseurAurore/Public/CA_Ui/CA_Foundation/CA_PopupWidget.h"
#include "ChasseurAurore/Public/CA_Ui/CA_Foundation/CA_CustomButton.h"
#include "CommonTextBlock.h"


UWidget* UCA_PopupWidget::NativeGetDesiredFocusTarget() const
{
	return CancelButton;
}

void UCA_PopupWidget::Confirm()
{
	DeactivateWidget();
	ConfirmEvent.Broadcast();
}

void UCA_PopupWidget::Cancel()
{ 
	DeactivateWidget();
	CancelEvent.Broadcast();
}

void UCA_PopupWidget::InitPopup(const FText& HeaderText, const FText& BodyText, const FText& ConfirmText,
	const FText& CancelText)
{
	HeaderTextBlock->SetText(HeaderText);
	BodyTextBlock->SetText(BodyText);
	
	ConfirmButton->SetButtonText(ConfirmText);
	CancelButton->SetButtonText(CancelText);
	
	ConfirmButton->OnClicked().AddUObject(this, &UCA_PopupWidget::Confirm);
	CancelButton->OnClicked().AddUObject(this, &UCA_PopupWidget::Cancel);
}
