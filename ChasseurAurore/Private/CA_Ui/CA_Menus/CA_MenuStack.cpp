// Fill out your copyright notice in the Description page of Project Settings.

#include "ChasseurAurore/Public/CA_Ui/CA_Menus/CA_MenuStack.h"
#include "TimerManager.h"
#include "Kismet/KismetSystemLibrary.h"
#include "Blueprint/WidgetBlueprintLibrary.h"
#include "CA_Ui/CA_Foundation/CA_CustomButton.h"
#include "CA_Ui/CA_Menus/CA_LoadMenu.h"
#include "ChasseurAurore/Public/CA_Ui/CA_Foundation/CA_PopupWidget.h"
#include "ChasseurAurore/Public/CA_Ui/CA_Menus/CA_MainMenu.h"
#include "ChasseurAurore/Public/CA_Ui/CA_Menus/CA_SettingsPage.h"
#include "Widgets/CommonActivatableWidgetContainer.h"

void UCA_MenuStack::NativeOnInitialized() 
{
	Super::NativeOnInitialized();
	
	// Set input mode to ui only
	GetOwningPlayer()->SetInputMode(FInputModeUIOnly());
	GetOwningPlayer()->bShowMouseCursor = true;
	
	// Set focus to the viewport, so we do not need to click inside the viewport first for the controls to work.
	UWidgetBlueprintLibrary::SetFocusToGameViewport();
	
	GetWorld()->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateWeakLambda(this, [this]
	{
		MainStack->AddWidget<UCA_MainMenu>(MainMenuClass, [this](UCA_MainMenu& Menu)
		{
			Menu.GetLoadBtn()->OnClicked().AddUObject(this, &ThisClass::OpenLoadMenu);
			Menu.GetSettingsBtn()->OnClicked().AddUObject(this, &ThisClass::OpenSettings);
			Menu.GetQuitBtn()->OnClicked().AddUObject(this, &ThisClass::OpenQuitPopup);
		});
	}));
}

void UCA_MenuStack::OpenLoadMenu()
{
	MainStack->AddWidget(LoadPageClass);
}

void UCA_MenuStack::OpenSettings()
{
	MainStack->AddWidget(SettingsPageClass);
}

void UCA_MenuStack::OpenQuitPopup()
{
	PopupStack->AddWidget<UCA_PopupWidget>(PopupMenuClass, [this](UCA_PopupWidget& Popup)
	{
		Popup.InitPopup(NSLOCTEXT("MainMenu", "QuitHeader", "Quit Game?"),
						NSLOCTEXT("MainMenu", "QuitBody", "Do you really want to quit the game?"),
						NSLOCTEXT("MainMenu", "Quit", "Quit"),
						NSLOCTEXT("MainMenu", "No", "No"));

		Popup.OnConfirmEvent().AddWeakLambda(this, [this]()
		{
			UKismetSystemLibrary::QuitGame(this, GetOwningPlayer(), EQuitPreference::Quit, false);
		});
	});
}

