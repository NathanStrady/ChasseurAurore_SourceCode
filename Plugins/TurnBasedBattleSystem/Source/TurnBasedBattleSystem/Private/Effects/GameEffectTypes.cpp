// Fill out your copyright notice in the Description page of Project Settings.

#include "Effects/GameEffectTypes.h"
#include "Effects/CA_GameEffect.h"

FGameEffectSpec::FGameEffectSpec(const UCA_GameEffect* InEffectCDO, UCA_AbilitySystemComponent* InInstigator,
                                 UObject* InSourceObject) : EffectCDO(InEffectCDO), Instigator(InInstigator), SourceObject(InSourceObject)
{
	if (const UCA_GameEffect* Def = GetEffectDef())
	{
		DurationTurns = Def->TurnDurationMagnitude;
	}
}

bool FActiveGameEffectSpec::TickTurn()
{
	if (!Spec.GetEffectDef() || Spec.GetEffectDef()->DurationPolicy != Turns)
	{
		return false;
	}
	
	TurnsRemaining = FMath::Max(0, TurnsRemaining - 1);
	return TurnsRemaining <= 0;
}
