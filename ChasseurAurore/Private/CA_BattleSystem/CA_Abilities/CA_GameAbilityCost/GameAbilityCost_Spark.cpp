// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Abilities/CA_GameAbilityCost/GameAbilityCost_Spark.h"

#include "Ability/CA_GameAbility.h"
#include "CA_Utils/CA_Save/CA_PlayerState.h"
#include "Kismet/GameplayStatics.h"

bool UGameAbilityCost_Spark::CheckCost(const UCA_GameAbility* Ability) const
{
	const ACA_PlayerState* PS = Cast<ACA_PlayerState>(UGameplayStatics::GetPlayerState(Ability->OwningAbilitySystemComponent, 0));
	return PS && PS->GetSparks() >= SparkAmount;
}

void UGameAbilityCost_Spark::ApplyCost(const UCA_GameAbility* Ability) const
{
	ACA_PlayerState* PS = Cast<ACA_PlayerState>(UGameplayStatics::GetPlayerState(Ability->OwningAbilitySystemComponent, 0));
	if (!PS)
	{
		return;
	}
	PS->ConsumeSparks(SparkAmount);
}
