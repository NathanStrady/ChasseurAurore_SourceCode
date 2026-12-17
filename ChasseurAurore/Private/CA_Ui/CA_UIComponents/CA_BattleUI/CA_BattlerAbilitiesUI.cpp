// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_BattlerAbilitiesUI.h"

#include "CA_Ui/CA_ViewModels/CA_AbilityVM.h"
#include "CA_Ui/CA_UIComponents/CA_BattleUI/CA_AbilityButton.h"
#include "Components/horizontalBox.h"

void UCA_BattlerAbilitiesUI::SetAbilities(const TArray<UCA_AbilityVM*>& Abilities)
{
	if (!HBoxSkills)
	{
		return;
	}
	
	if (!SkillButtonWidget)
	{
		UE_LOG(LogTemp, Error, TEXT("%s: SkillButtonWidget is not set in Class Defaults"), *GetName());
		return;
	}
	
	HBoxSkills->ClearChildren();
	AbilityButtons.Empty();
	
	for (UCA_AbilityVM* Ability : Abilities)
	{
		if (!IsValid(Ability)) continue;
		
		UCA_AbilityButton* SkillButton = CreateWidget<UCA_AbilityButton>(this, SkillButtonWidget);
		if (!SkillButton) continue;
		
		SkillButton->SetAbilityVM(Ability);
		SkillButton->OnAbilityHoveredSignature.AddUObject(this, &UCA_BattlerAbilitiesUI::HandleAbilityHovered);
		HBoxSkills->AddChild(SkillButton);
		AbilityButtons.Add(SkillButton);
	}
}

void UCA_BattlerAbilitiesUI::HandleAbilityHovered(UCA_AbilityVM* AbilityVM, bool bHovered)
{
	OnAbilityHoveredSignature.Broadcast(AbilityVM, bHovered);
}

void UCA_BattlerAbilitiesUI::ClearAbilityButtons()
{
	HBoxSkills->ClearChildren();
	AbilityButtons.Empty();
}
