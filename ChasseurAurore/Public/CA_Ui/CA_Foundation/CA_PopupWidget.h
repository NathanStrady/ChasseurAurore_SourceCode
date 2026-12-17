// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_PopupWidget.generated.h"

class UCA_CustomButton;
class UCommonTextBlock;

DECLARE_EVENT(UCA_PopupWidget, FPopupEvent);

UCLASS()
class CHASSEURAURORE_API UCA_PopupWidget : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
	protected:
	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* HeaderTextBlock;
	
	UPROPERTY(meta = (BindWidget))
	UCommonTextBlock* BodyTextBlock;
	
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* CancelButton;
	
	UPROPERTY(meta = (BindWidget))
	UCA_CustomButton* ConfirmButton;
	
	FPopupEvent ConfirmEvent;
	FPopupEvent CancelEvent;
	
	virtual UWidget* NativeGetDesiredFocusTarget() const override;
	
	virtual void Confirm();
	virtual void Cancel();
	
public : 
	
	FPopupEvent& OnConfirmEvent() { return ConfirmEvent; }
	FPopupEvent& OnCancelEvent() { return CancelEvent; }
	
	/** 
	 * 
	 */
	virtual void InitPopup(const FText& HeaderText, const FText& BodyText, const FText& ConfirmText, const FText& CancelText);
};
