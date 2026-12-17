// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_AbilityTooltip.h"
#include "CA_Ui/CA_ViewModels/CA_AbilityVM.h"
#include "CommonTextBlock.h"
#include "Components/Image.h"

void UCA_AbilityTooltip::NativeConstruct()
{
	Super::NativeConstruct();
}

void UCA_AbilityTooltip::SetAbilityVM(UCA_AbilityVM* AbilityViewModel)
{
	AbilityVM = AbilityViewModel;
}

void UCA_AbilityTooltip::UpdateAbilityToolTip()
{
	check(AbilityVM);
	
	if (IsValid(AbilityNameText))
	{
		AbilityNameText->SetText(AbilityVM->AbilityName);
	}
	
	if (IsValid(AbilityDescriptionText))
	{
		AbilityDescriptionText->SetText(AbilityVM->AbilityDescription);
		UE_LOG(LogTemp, Warning, TEXT("Description: %s"), *AbilityVM->AbilityDescription.ToString());
	}
	
	if (IsValid(AbilityDamageText))
	{
		AbilityDamageText->SetText(FText::FromString(AbilityVM->AbilityDamage));
	}
	
	if (IsValid(AbilityCostText))
	{
		AbilityCostText->SetText(FText::FromString(AbilityVM->AbilityCost));
	}
	
	if (AbilityIcon)
	{
		AbilityIcon->SetBrush(AbilityVM->AbilityIconBrush);
	}
	
	if (AbilityRangeImage)
	{
		AbilityRangeImage->SetBrush(AbilityVM->AbilityRangeBrush);
	}
}

void UCA_AbilityTooltip::NativeDestruct()
{
	Super::NativeDestruct();
}
