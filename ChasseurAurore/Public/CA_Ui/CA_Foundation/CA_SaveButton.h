// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_CustomButton.h"
#include "CommonTextBlock.h"
#include "CA_SaveButton.generated.h"

class UCommonTextBlock;
class UImage;

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnEventClick,FString /*SaveName*/ ,int32 /*Index*/);

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_SaveButton : public UCA_CustomButton
{
	GENERATED_BODY()
	
public:
	
	// Functions 
	UFUNCTION(BlueprintCallable)
	void SetIndex(int32 InIndex) { Index = InIndex; }
	
	UFUNCTION(BlueprintCallable)
	void SetName(const FString& InName)
	{
		SaveSlotName = FString::Printf(TEXT("%s %d"), *InName, Index + 1);
		NameSlot->SetText(FText::FromString(SaveSlotName));
	}
	
	FOnEventClick OnButtonClick;
	
private:
	
	virtual void NativeOnInitialized() override;
	
	virtual void NativeOnClicked() override
	{
		Super::NativeOnClicked();
		OnButtonClick.Broadcast(SaveSlotName, Index);
	};
	
	// Text
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> NameSlot = nullptr; 
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonTextBlock> PlayTimeSlot = nullptr;
	
	int32 Index = 0;
	FString SaveSlotName = "";
};
