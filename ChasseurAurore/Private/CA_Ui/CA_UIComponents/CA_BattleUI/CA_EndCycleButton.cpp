// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_EndCycleButton.h"

#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattleController.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattlerSelectionComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"

void UCA_EndCycleButton::NativeConstruct()
{
	Super::NativeConstruct();
	
	if (APlayerController* PC = GetOwningPlayer())
	{
		if (UCA_BattlerSelectionComponent* Selection = PC->FindComponentByClass<UCA_BattlerSelectionComponent>())
		{
			SelectionComponent = Selection;
			InputPhaseHandle = Selection->OnInputPhaseChanged.AddUObject(this, &UCA_EndCycleButton::HandleInputPhaseChanged);
		}
	}

	RefreshEnabled();
}

void UCA_EndCycleButton::NativeOnClicked()
{
	Super::NativeOnClicked();

	UCA_BattleManager* Manager = BattleManager.Get();
	if (!Manager || !Manager->CanEndCycle())
	{
		return;
	}
	
	if (UCA_BattlerSelectionComponent* Selection = SelectionComponent.Get())
	{
		Selection->SelectBattler(nullptr);
	}

	Manager->RequestEndCycle();
}

void UCA_EndCycleButton::NativeDestruct()
{
	Unbind();

	if (UCA_BattlerSelectionComponent* Selection = SelectionComponent.Get())
	{
		Selection->OnInputPhaseChanged.Remove(InputPhaseHandle);
	}
	InputPhaseHandle.Reset();
	SelectionComponent.Reset();

	Super::NativeDestruct();
}

void UCA_EndCycleButton::BindToBattleManager(UCA_BattleManager* InBattleManager)
{
	Unbind();
	BattleManager = InBattleManager;

	if (InBattleManager)
	{
		InBattleManager->OnCanEndCycleChanged.AddDynamic(this, &UCA_EndCycleButton::HandleCanEndCycleChanged);
	}
	RefreshEnabled();
}

void UCA_EndCycleButton::Unbind()
{
	if (UCA_BattleManager* Manager = BattleManager.Get())
	{
		Manager->OnCanEndCycleChanged.RemoveDynamic(this, &UCA_EndCycleButton::HandleCanEndCycleChanged);
	}
	BattleManager.Reset();
	RefreshEnabled();
}

void UCA_EndCycleButton::HandleCanEndCycleChanged(bool bCanEndCycle)
{
	RefreshEnabled();
}

void UCA_EndCycleButton::HandleInputPhaseChanged(ECA_InputPhase NewPhase)
{
	RefreshEnabled();
}

void UCA_EndCycleButton::RefreshEnabled()
{
	const UCA_BattleManager* Manager = BattleManager.Get();
	const bool bBattleAllows = Manager && Manager->CanEndCycle();

	const UCA_BattlerSelectionComponent* Selection = SelectionComponent.Get();
	const bool bNotExecuting = !Selection || Selection->GetPhase() != ECA_InputPhase::Executing;
	const bool bNoSelection = !Selection || Selection->GetSelectedBattler() == nullptr;
	
	SetIsInteractionEnabled(bBattleAllows && bNotExecuting && bNoSelection);
}