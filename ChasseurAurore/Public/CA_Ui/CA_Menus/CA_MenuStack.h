// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonUserWidget.h"
#include "CA_MenuStack.generated.h"

class UCA_PopupWidget;
class UCA_SettingsPage;
class UCA_MainMenu;
class UCA_LoadMenu;
class UCommonActivatableWidgetStack;

UCLASS()
class CHASSEURAURORE_API UCA_MenuStack : public UCommonUserWidget
{
	GENERATED_BODY()
	
	protected:
	
	UPROPERTY(meta = (BindWidget))
	UCommonActivatableWidgetStack* MainStack;
	
	UPROPERTY(meta = (BindWidget))
	UCommonActivatableWidgetStack* PopupStack;
	
	UPROPERTY(EditAnywhere, Category = "Container")
	TSubclassOf<UCA_MainMenu> MainMenuClass;
	UPROPERTY(EditAnywhere, Category = "Container")
	TSubclassOf<UCA_SettingsPage> SettingsPageClass;
	UPROPERTY(EditAnywhere, Category = "Container")
	TSubclassOf<UCA_LoadMenu> LoadPageClass;
	UPROPERTY(EditAnywhere, Category = "Container")
	TSubclassOf<UCA_PopupWidget> PopupMenuClass;
	
	virtual void NativeOnInitialized() override;
	
	virtual void OpenLoadMenu();
	virtual void OpenSettings();
	virtual void OpenQuitPopup();
};
