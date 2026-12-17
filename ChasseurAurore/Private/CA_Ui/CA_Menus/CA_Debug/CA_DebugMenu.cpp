// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_Menus/CA_Debug/CA_DebugMenu.h"
#include "CommonActivatableWidgetSwitcher.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattlerSelectionComponent.h"
#include "CA_Ui/CA_Foundation/CA_TabList.h"
#include "CA_UI/CA_Foundation/CA_CustomButton.h"

TOptional<FUIInputConfig> UCA_DebugMenu::GetDesiredInputConfig() const
{
	FUIInputConfig Config(ECommonInputMode::All, EMouseCaptureMode::CaptureDuringMouseDown);
	return Config;
}

void UCA_DebugMenu::NativePreConstruct()
{
	Super::NativePreConstruct();
}

void UCA_DebugMenu::NativeConstruct()
{
	Super::NativeConstruct();
	
	OnNativeVisibilityChanged.AddUObject(this, &UCA_DebugMenu::InternalVisiblityChanged);

	TabList->SetLinkedSwitcher(Switcher);
	
	for (int32 i = 0; i < Switcher->GetChildrenCount(); i++)
	{
		const FName TabID(*FString::Printf(TEXT("TabID_%d"), i));
		
		TabList->RegisterTab(TabID, TabButtonWidget, Switcher->GetChildAt(i), i);
		
		if (UCA_CustomButton* Button = Cast<UCA_CustomButton>(TabList->GetTabButtonBaseByID(TabID)))
		{
			const FText Text = TabNames.IsValidIndex(i)
			? TabNames[i]
			: FText::Format(NSLOCTEXT("Debug", "TabFallback", "Tab {0}"), i);
			
			Button->SetButtonText(Text);
			Button->SetIsFocusable(false);
		}
	}
}

void UCA_DebugMenu::NativeDestruct()
{
	OnNativeVisibilityChanged.RemoveAll(this);
	if (const APlayerController* PC = GetOwningPlayer())
	{
		if (UCA_BattlerSelectionComponent* Selection = PC->FindComponentByClass<UCA_BattlerSelectionComponent>())
		{
			Selection->SetDebugMode(false);
		}
	}
	Super::NativeDestruct();
}


void UCA_DebugMenu::SetControllerDebugOverride(bool bEnabled) const
{
	const APlayerController* const PC = GetOwningPlayer();
	if (!ensureMsgf(IsValid(PC), TEXT("%s::SetControllerDebugOverride(): Owning player is invalid."), *GetNameSafe(this)))
	{
		return;
	}

	UCA_BattlerSelectionComponent* const Selection = PC->FindComponentByClass<UCA_BattlerSelectionComponent>();
	if (!ensureMsgf(Selection, TEXT("%s::SetControllerDebugOverride(): No UCA_BattlerSelectionComponent on %s."), *GetNameSafe(this), *GetNameSafe(PC)))
	{
		return;
	}
	Selection->SetDebugMode(bEnabled);
}

void UCA_DebugMenu::InternalVisiblityChanged(const ESlateVisibility NewVisibility) const
{
	SetControllerDebugOverride(NewVisibility == ESlateVisibility::Visible);
}
