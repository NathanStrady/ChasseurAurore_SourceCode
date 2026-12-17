// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_Menus/CA_SettingsPage.h"
#include "CA_Ui/CA_Foundation/CA_TabList.h"
#include "CA_Ui/CA_Foundation/CA_CustomButton.h"
#include "CommonActivatableWidgetSwitcher.h"
#include "CommonActivatableWidget.h"
#include "CommonHierarchicalScrollBox.h"


void UCA_SettingsPage::NativePreConstruct()
{
	Super::NativePreConstruct();
}

void UCA_SettingsPage::NativeConstruct()
{
	Super::NativeConstruct();
	
	TabList->SetLinkedSwitcher(Switcher);
	
	for (int i = 0; i < Switcher->GetChildrenCount(); i++)
	{
		index = i;
		
		TabList->RegisterTab(FName("Tab: " + index), ListButton,Switcher->GetChildAt(index), index);
	}
	
	ExitButton->OnClicked().AddUObject(this, &UCommonActivatableWidget::DeactivateWidget);
}

void UCA_SettingsPage::ApplyChanges()
{
}

void UCA_SettingsPage::ResetChanges()
{
}

void UCA_SettingsPage::InitSettings()
{
}

TObjectPtr<UCA_CustomButton> UCA_SettingsPage::GetExitButton()
{
	return ExitButton;
}


