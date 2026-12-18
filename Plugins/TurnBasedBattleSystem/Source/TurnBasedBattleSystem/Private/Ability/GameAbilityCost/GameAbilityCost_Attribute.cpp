// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability/GameAbilityCost/GameAbilityCost_Attribute.h"

bool UGameAbilityCost_Attribute::CheckCost(const UCA_GameAbility* Ability) const
{
	return Super::CheckCost(Ability);
}

void UGameAbilityCost_Attribute::ApplyCost(const UCA_GameAbility* Ability) const
{
	Super::ApplyCost(Ability);
}
