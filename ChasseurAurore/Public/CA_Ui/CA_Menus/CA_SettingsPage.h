// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_SettingsPage.generated.h"

class UCA_TabList;
class UCommonHierarchicalScrollBox;
class UCommonActivatableWidgetSwitcher;
class UCA_CustomButton;

UCLASS()
class CHASSEURAURORE_API UCA_SettingsPage : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
protected:

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCA_TabList> TabList = nullptr;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetSwitcher> Switcher = nullptr;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCA_CustomButton> ExitButton = nullptr;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCA_CustomButton> ApplyButton = nullptr;
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCA_CustomButton> ResetButton = nullptr;
	
	UPROPERTY(EditAnywhere)
	TSubclassOf<UCA_CustomButton> ListButton = nullptr;
	
	int index = 0;
	
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	
	virtual void ApplyChanges();
	virtual void ResetChanges();

public:
	
	virtual void InitSettings();
	
	virtual TObjectPtr<UCA_CustomButton> GetExitButton();
};
