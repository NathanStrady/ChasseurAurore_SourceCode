// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability/BaseAbilitySet.h"
#include "Ability/CA_GameAbility.h"
#include "Ability/GameAbilityDefinition.h"
#include "Components/CA_AbilitySystemComponent.h"

void UBaseAbilitySet::GiveToAbilitySystem(UCA_AbilitySystemComponent* ASC) const
{
	check(ASC)
	for (int32 AbilityIndex = 0; AbilityIndex < GrantedGameAbilities.Num(); AbilityIndex++)
	{
		FBaseAbilitySet_GameAbility AbilityToGrant = GrantedGameAbilities[AbilityIndex];
		if (!IsValid(AbilityToGrant.Definition))
		{
			continue;
		}
		ASC->GiveAbility(AbilityToGrant.Definition);
	}
}
