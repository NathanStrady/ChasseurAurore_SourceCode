// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase_Player.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerTags.h"

UCA_BattlePhase_Player::UCA_BattlePhase_Player()
{
	Type = ECA_BattlePhase::Player;
	Priority = 100;
}

bool UCA_BattlePhase_Player::WantsToRun() const
{
	for (const ACA_Battler* Battler : Battle->GetAvailableBattlers())
	{
		if (IsValid(Battler) && Battler->GetBattlerType().MatchesTag(CA_BattlerTags::Battler_Type_Survivor))
		{
			return true;
		}
	}
	return false;
}