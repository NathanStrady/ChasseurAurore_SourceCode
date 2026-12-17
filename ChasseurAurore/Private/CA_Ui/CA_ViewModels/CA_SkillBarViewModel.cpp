// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_Ui/CA_ViewModels/CA_SkillBarViewModel.h"

#include "CA_BattleSystem/CA_Abilities/CA_BaseGameAbility.h"
#include "CA_BattleSystem/CA_Abilities/CA_GridAbility.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "CA_Ui/CA_ViewModels/CA_AbilityVM.h"
#include "CA_BattleSystem/CA_AbilitySystemComponent/CA_BaseAbilitySystemComponent.h"

/**
 * This function create the buttons ability of the owned abilities that the battler have
 * @param Battler The survivor the player selected
 */
void UCA_SkillBarViewModel::InitializeWithBattler(ACA_Battler* Battler)
{
	if (IsValid(ASC))
	{
		ASC->OnAbilitiesChanged.RemoveDynamic(this, &UCA_SkillBarViewModel::RebuildAbilities);
	}
	
	ASC = Battler ? Cast<UCA_AbilitySystemComponent>(Battler->GetAbilitySystemComponent()) : nullptr;
	
	if (!IsValid(ASC))
	{
		Abilities.Reset();
		UE_MVVM_BROADCAST_FIELD_VALUE_CHANGED(Abilities);
		return;
	}
	
	ASC->OnAbilitiesChanged.AddDynamic(this, &UCA_SkillBarViewModel::RebuildAbilities);
	RebuildAbilities();
}

/**
 * Will update the informations of the abilities of the new selected battler
 */
void UCA_SkillBarViewModel::RebuildAbilities()
{
	if (!IsValid(ASC))
		return;

	TArray<TObjectPtr<UCA_AbilityVM>> NewAbilities;

	for (UCA_GameAbility* Ability : ASC->GetActivatableAbilities())
	{
		if (!IsValid(Ability))
			continue;
		
		// TODO : TO BURN THE WITCH
		const UCA_GridAbility* GridAbility  = Cast<UCA_GridAbility>(Ability);
		if (GridAbility && !GridAbility ->IsConsumingActions())
		{
			continue;
		}

		UCA_AbilityVM* AbilityVM = NewObject<UCA_AbilityVM>(this);
		AbilityVM->Init(ASC, Ability);
		NewAbilities.Add(AbilityVM);
	}
	UE_MVVM_SET_PROPERTY_VALUE(Abilities, NewAbilities);
}
