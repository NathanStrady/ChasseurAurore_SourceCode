// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_AbilityButton.h"

#include "Ability/CA_GameAbility.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattlerSelectionComponent.h"
#include "CA_Ui/CA_ViewModels/CA_AbilityVM.h"
#include "Components/Image.h"
#include "UI/Widgets/Button/GridButtonAction.h"

UCA_AbilityButton::UCA_AbilityButton(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	bSelectable = true;
	bToggleable = true;
}

void UCA_AbilityButton::NativeConstruct()
{
	Super::NativeConstruct();
	UE_LOG(LogTemp, Warning, TEXT("Button CONSTRUCT %s %p"), *GetName(), this)

	const APlayerController* PC = GetOwningPlayer();
	if (!ensureMsgf(IsValid(PC), TEXT("UCA_AbilityButton::NativeConstruct(): Player Controller is invalid."))) return;

	SelectionComponent = PC->FindComponentByClass<UCA_BattlerSelectionComponent>();
	if (!ensureMsgf(SelectionComponent, TEXT("UCA_AbilityButton::NativeConstruct(): No selection component on the controller."))) return;

	SelectionComponent->OnInputPhaseChanged.AddUObject(this, &UCA_AbilityButton::InternalInputPhaseChanged);
	InternalInputPhaseChanged(SelectionComponent->GetPhase());
}

void UCA_AbilityButton::NativeDestruct()
{
	if (IsValid(SelectionComponent))
	{
		SelectionComponent->OnInputPhaseChanged.RemoveAll(this);
	}
	Super::NativeDestruct();
}

void UCA_AbilityButton::NativeOnHovered()
{
	Super::NativeOnHovered();
	OnAbilityHoveredSignature.Broadcast(AbilityVM, true);
}

void UCA_AbilityButton::NativeOnUnhovered()
{
	Super::NativeOnUnhovered();
	OnAbilityHoveredSignature.Broadcast(AbilityVM, false);
}

void UCA_AbilityButton::NativeOnSelected(bool bBroadcast)
{
	Super::NativeOnSelected(bBroadcast);
	if (!IsValid(SelectionComponent) || !IsValid(AbilityVM) || IsMyAbilitySelected()) 
		return;

	SelectionComponent->SelectAbility(AbilityVM->GetAbilityClass());
	
	if (!IsMyAbilitySelected())
	{
		SetIsSelected(false, false);
	}
}

void UCA_AbilityButton::NativeOnDeselected(bool bBroadcast)
{
	Super::NativeOnDeselected(bBroadcast);
	if (IsValid(SelectionComponent) && IsMyAbilitySelected())
	{
		SelectionComponent->Cancel();  
	}
}

bool UCA_AbilityButton::IsMyAbilitySelected() const
{
	if (!IsValid(SelectionComponent) || !IsValid(AbilityVM)) return false;
	
	const UCA_GameAbility* Selected = SelectionComponent->GetSelectedAbility();
	const ECA_InputPhase Phase = SelectionComponent->GetPhase();
	return IsValid(Selected)
		&& Selected->GetClass() == AbilityVM->GetAbilityClass().Get()
		&& (Phase == ECA_InputPhase::Targeting || Phase == ECA_InputPhase::Executing);
}


void UCA_AbilityButton::InternalInputPhaseChanged(ECA_InputPhase NewPhase)
{
	SetIsSelected(IsMyAbilitySelected(), false);
	SetIsEnabled(NewPhase != ECA_InputPhase::Executing);
}

void UCA_AbilityButton::SetAbilityVM(UCA_AbilityVM* AbilityViewModel)
{
	AbilityVM = AbilityViewModel;
	
	if (IsValid(AbilityVM) && IMG_Icon)
	{
		IMG_Icon->SetBrush(AbilityVM->AbilityIconBrush);
	}
} 
