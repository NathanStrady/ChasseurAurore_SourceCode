// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "CA_DebugMenu.generated.h"

class UCA_TabList;
class UCA_CustomButton;
class UCommonActivatableWidgetSwitcher;


UCLASS()
class CHASSEURAURORE_API UCA_DebugMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	
	virtual TOptional<FUIInputConfig> GetDesiredInputConfig() const override;
	
protected:
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCA_TabList> TabList = nullptr;
	
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UCommonActivatableWidgetSwitcher> Switcher = nullptr;
	
	UPROPERTY(EditAnywhere, Category = DebugMenu)
	TSubclassOf<UCA_CustomButton> TabButtonWidget = nullptr;
	
	UPROPERTY(EditAnywhere, Category = Tabs)
	TArray<FText> TabNames = {};
	
	virtual void NativePreConstruct() override;
	virtual void NativeConstruct() override;
	virtual void NativeDestruct() override;

	
private:
	void SetControllerDebugOverride(bool bEnabled) const;
	void InternalVisiblityChanged(const ESlateVisibility NewVisibility) const;
};
