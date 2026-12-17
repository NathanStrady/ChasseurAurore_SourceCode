// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_EndBattlerTurnButton.h"

#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattlerSelectionComponent.h"

void UCA_EndBattlerTurnButton::NativeConstruct()
{
	Super::NativeConstruct();

	if (APlayerController* PC = GetOwningPlayer())
	{
		if (UCA_BattlerSelectionComponent* Selection = PC->FindComponentByClass<UCA_BattlerSelectionComponent>())
		{
			SelectionComponent = Selection;
			InputPhaseHandle = Selection->OnInputPhaseChanged.AddUObject(this, &UCA_EndBattlerTurnButton::HandleInputPhaseChanged);
			SelectedBattlerHandle = Selection->OnSelectedBattlerChanged.AddUObject(this, &UCA_EndBattlerTurnButton::HandleSelectedBattlerChanged);
		}
	}

	RefreshEnabled();
}

void UCA_EndBattlerTurnButton::NativeDestruct()
{
	Unbind();

	if (UCA_BattlerSelectionComponent* Selection = SelectionComponent.Get())
	{
		Selection->OnInputPhaseChanged.Remove(InputPhaseHandle);
		Selection->OnSelectedBattlerChanged.Remove(SelectedBattlerHandle);
	}
	InputPhaseHandle.Reset();
	SelectedBattlerHandle.Reset();
	SelectionComponent.Reset();

	Super::NativeDestruct();
}

void UCA_EndBattlerTurnButton::NativeOnClicked()
{
	Super::NativeOnClicked();

	UCA_BattleManager* Manager = BattleManager.Get();
	UCA_BattlerSelectionComponent* Selection = SelectionComponent.Get();
	if (!Manager || !Selection)
	{
		return;
	}

	ACA_Battler* Battler = Selection->GetSelectedBattler();
	if (!Manager->CanEndBattlerTurn(Battler))
	{
		return;
	}

	// Deselect first: cancels any targeting in progress and returns the flow to battler selection.
	Selection->SelectBattler(nullptr);
	Manager->RequestEndBattlerTurn(Battler);
}

void UCA_EndBattlerTurnButton::BindToBattleManager(UCA_BattleManager* InBattleManager)
{
	Unbind();
	BattleManager = InBattleManager;

	if (InBattleManager)
	{
		InBattleManager->OnCanEndCycleChanged.AddDynamic(this, &UCA_EndBattlerTurnButton::HandleCanEndCycleChanged);
	}
	RefreshEnabled();
}

void UCA_EndBattlerTurnButton::Unbind()
{
	if (UCA_BattleManager* Manager = BattleManager.Get())
	{
		Manager->OnCanEndCycleChanged.RemoveDynamic(this, &UCA_EndBattlerTurnButton::HandleCanEndCycleChanged);
	}
	BattleManager.Reset();
	RefreshEnabled();
}

void UCA_EndBattlerTurnButton::HandleCanEndCycleChanged(bool bCanEndCycle)
{
	RefreshEnabled();
}

void UCA_EndBattlerTurnButton::HandleInputPhaseChanged(ECA_InputPhase NewPhase)
{
	RefreshEnabled();
}

void UCA_EndBattlerTurnButton::HandleSelectedBattlerChanged(ACA_Battler* OldBattler, ACA_Battler* NewBattler)
{
	RefreshEnabled();
}

void UCA_EndBattlerTurnButton::RefreshEnabled()
{
	const UCA_BattleManager* Manager = BattleManager.Get();
	const UCA_BattlerSelectionComponent* Selection = SelectionComponent.Get();

	const ACA_Battler* Battler = Selection ? Selection->GetSelectedBattler() : nullptr;
	const bool bBattleAllows = Manager && Manager->CanEndBattlerTurn(Battler);
	
	const bool bNotExecuting = !Selection || Selection->GetPhase() != ECA_InputPhase::Executing;

	SetIsInteractionEnabled(bBattleAllows && bNotExecuting);
}

