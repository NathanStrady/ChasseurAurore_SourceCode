// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Abilities/CA_BaseGameAbility.h"

#include "CA_BattleSystem/CA_Abilities/CA_AbilitiesTags.h"
#include "CA_BattleSystem/CA_Abilities/CA_GameAbilityFragments/CA_AbilityFragment_AbilityTypeTags.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "Engine/World.h"

UWorld* UCA_BaseGameAbility::GetWorld() const
{
	if (HasAnyFlags(RF_ClassDefaultObject)) return nullptr;
	return GetOuter() ? GetOuter()->GetWorld() : nullptr;
}

bool UCA_BaseGameAbility::CanActivateAbility()
{
	return Super::CanActivateAbility();
}

UCA_Battle* UCA_BaseGameAbility::GetBattle() const
{
	const UCA_BattleManager* const BattleManager = GetWorld()->GetSubsystem<UCA_BattleManager>();
	return BattleManager->GetCurrentBattle();
}

const UGameAbilityDefinition* UCA_BaseGameAbility::GetAbilityDef() const
{
	if (!AbilityDef)
	{
		return nullptr;
	}
	
	return AbilityDef;
}
