// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase_Abyss.h"

#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"
#include "CA_BattleSystem/CA_Battler/CA_Monster.h"

UCA_BattlePhase_Abyss::UCA_BattlePhase_Abyss()
{
	Type = ECA_BattlePhase::Abyss;
	Priority = 200;
}

void UCA_BattlePhase_Abyss::Shutdown()
{
	UnbindActiveMonster();
	TurnQueue.Reset();
	Super::Shutdown();
}

void UCA_BattlePhase_Abyss::NotifyPlayerAction()
{
	for (ACA_Battler* Battler : Battle->GetBattlersInCombat())
	{
		if (ACA_Monster* Monster = Cast<ACA_Monster>(Battler); IsValid(Monster))
		{
			Monster->TickTurnCountDown();
			TryEnqueueMonster(Monster);
		}
	}
}

void UCA_BattlePhase_Abyss::NotifyEndCycle(const int32 TickCount)
{
	for (ACA_Battler* Battler : Battle->GetBattlersInCombat())
	{
		ACA_Monster* Monster = Cast<ACA_Monster>(Battler);
		if (!IsValid(Monster))
		{
			continue;
		}

		for (int32 i = 0; i < TickCount; ++i)
		{
			Monster->TickTurnCountDown();
		}
		TryEnqueueMonster(Monster);
	}
}


void UCA_BattlePhase_Abyss::OnBegin()
{
	ProcessNextTurn();
}

void UCA_BattlePhase_Abyss::ProcessNextTurn()
{
	if (!IsRunning())
	{
		return;
	}

	while (!TurnQueue.IsEmpty())
	{
		FBattlePhaseAITurnEntry Entry;
		TurnQueue.HeapPop(Entry, FBattlePhaseAITurnPredicate());

		ACA_Monster* Monster = Entry.Monster.Get();
		if (!IsValid(Monster) || !Battle->IsInCombat(Monster))
		{
			continue;
		}

		ActiveMonster = Monster;
		ActiveFinishedHandle = Monster->OnMonsterTurnFinished.AddUObject(this, &ThisClass::InternalMonsterTurnFinished);

		Battle->OnAITurnStarted.Broadcast(Monster);
		Monster->StartAITurn();
		return;
	}

	Finish();
}

bool UCA_BattlePhase_Abyss::TryEnqueueMonster(ACA_Monster* Monster)
{
	if (!Monster->IsReadyToAct())
	{
		return false; 
	}
	
	const bool bAlreadyQueued = TurnQueue.ContainsByPredicate(
	   [Monster](const FBattlePhaseAITurnEntry& Entry)
	   {
		   return Entry.Monster.Get() == Monster;
	   });
	
	if (bAlreadyQueued)
	{
		return false;
	}
	
	TurnQueue.HeapPush({ 
		.Monster = Monster, 
		.Priority = Monster->GetTurnPriority(),
		.JoinOrder = Battle->GetJoinOrder(Monster) }, 
		FBattlePhaseAITurnPredicate());
	
	return true;
}

void UCA_BattlePhase_Abyss::InternalMonsterTurnFinished(ACA_Monster* Monster)
{
	if (Monster != ActiveMonster.Get())
	{
		return;
	}

	UnbindActiveMonster();
	Battle->EvaluateEnd();

	if (IsRunning())
	{
		Battle->GetWorld()->GetTimerManager().SetTimerForNextTick(FTimerDelegate::CreateUObject(this, &UCA_BattlePhase_Abyss::ProcessNextTurn));
	}
}

void UCA_BattlePhase_Abyss::UnbindActiveMonster()
{
	if (ACA_Monster* Monster = ActiveMonster.Get())
	{
		Monster->OnMonsterTurnFinished.Remove(ActiveFinishedHandle);
	}
	ActiveFinishedHandle.Reset();
	ActiveMonster.Reset();
}
