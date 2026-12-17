// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Command/CA_GridCommandBattle.h"

void UCA_GridCommandBattle::SetBattleContext(UCA_Battle* InBattle, ACA_Battler* InBattler)
{
	Battle = InBattle;
	Battler = InBattler;
}
