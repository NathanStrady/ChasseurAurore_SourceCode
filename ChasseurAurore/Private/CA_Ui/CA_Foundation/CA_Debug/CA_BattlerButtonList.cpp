// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_Foundation/CA_Debug/CA_BattlerButtonList.h"

#include "CA_Ui/CA_Foundation/CA_Debug/CA_BattlerButton.h"
#include "Components/horizontalBox.h"
#include "Components/PanelWidget.h"

void UCA_BattlerButtonList::AddBattler(UCA_BattlerDefinition* Definition)
{
	if (!ensureMsgf(ButtonBattlerContainer && ButtonClass && Definition, TEXT("UCA_BattlerButtonList::AddBattler() : Container, ButtonClass or Definition is invalid.")))
	{
		return;
	}

	for (const UCA_BattlerButton* Existing : Buttons)
	{
		if (Existing->BattlerDefinition == Definition)
		{
			return;
		}
	}

	UCA_BattlerButton* Button = CreateWidget<UCA_BattlerButton>(this, ButtonClass);
	Button->BattlerDefinition = Definition;
	Button->OnBattlerButtonClicked.AddUniqueDynamic(this, &UCA_BattlerButtonList::HandleButtonClicked);
	
	ButtonBattlerContainer->AddChild(Button);
	Buttons.Add(Button);
}

void UCA_BattlerButtonList::RemoveBattler(const UCA_BattlerDefinition* Definition)
{
	const int32 Index = Buttons.IndexOfByPredicate([Definition](const UCA_BattlerButton* Button)
	{
		 return Button->BattlerDefinition == Definition;
	});
	
	if (Index != INDEX_NONE)
	{
		Buttons[Index]->RemoveFromParent();
		Buttons.RemoveAt(Index);
	}
}

void UCA_BattlerButtonList::Rebuild()
{
	if (ButtonBattlerContainer)
	{
		ButtonBattlerContainer->ClearChildren();
	}
	Buttons.Reset();
	for (UCA_BattlerDefinition* Definition : InitialBattlers)
	{
		AddBattler(Definition);
	}
}

void UCA_BattlerButtonList::SelectButton(UCA_BattlerButton* Button)
{
	if (SelectedButton)
	{
		SelectedButton->SetIsSelected(false, false);
	}

	SelectedButton = Button;

	if (SelectedButton)
	{
		SelectedButton->SetIsSelected(true, false);
		OnBattlerSelected.Broadcast(SelectedButton->BattlerDefinition);
	}
}

void UCA_BattlerButtonList::NativePreConstruct()
{
	Super::NativePreConstruct();
	Rebuild();
}

void UCA_BattlerButtonList::NativeConstruct()
{
	Super::NativeConstruct();
}

void UCA_BattlerButtonList::HandleButtonClicked(UCA_BattlerButton* BattlerButtonSelected)
{
	if (!BattlerButtonSelected)
	{
		return;
	}

	if (SelectedButton == BattlerButtonSelected)
	{
		BattlerButtonSelected->SetIsSelected(true, false);
		return;
	}
	
	SelectButton(BattlerButtonSelected);
}
