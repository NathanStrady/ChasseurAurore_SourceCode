// Fill out your copyright notice in the Description page of Project Settings.

#pragma once


#include "CoreMinimal.h"
#include "CommonButtonBase.h"
#include "CA_CustomButton.generated.h"

class UObject;
struct FFrame;

class UCommonTextBlock;

UCLASS()
class CHASSEURAURORE_API UCA_CustomButton : public UCommonButtonBase
{
	GENERATED_BODY()
	
protected:
	
	// UUserWidget interface
	virtual void NativePreConstruct() override;
	// End of UUserWidget interface

	// UCommonButtonBase interface
	virtual void UpdateInputActionWidget() override;
	virtual void OnInputMethodChanged(ECommonInputType CurrentInputType) override;
	// End of UCommonButtonBase interface
	
	virtual void NativeOnAddedToFocusPath(const FFocusEvent& InFocusEvent) override;
	virtual void NativeOnRemovedFromFocusPath(const FFocusEvent& InFocusEvent) override;
	
	virtual void HandleFocusReceived() override;
	virtual void HandleFocusLost() override;

	void RefreshButtonText();
	
	UFUNCTION(BlueprintImplementableEvent)
	void UpdateButtonText(const FText& InText);

	UFUNCTION(BlueprintImplementableEvent)
	void UpdateButtonStyle();
	
public:
	
	UFUNCTION(BlueprintCallable)
	virtual void SetButtonText(const FText& Text);
	
private:
	UPROPERTY(EditAnywhere, Category="Button", meta=(InlineEditConditionToggle))
	uint8 bOverride_ButtonText : 1;
	
	UPROPERTY(EditAnywhere, Category = "Button", meta=( editcondition="bOverride_ButtonText" ))
	FText ButtonText;
};
