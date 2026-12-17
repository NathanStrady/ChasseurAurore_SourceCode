// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase.h"

void UCA_BattlePhase::Initialize(UCA_Battle* InBattle)
{
	check(InBattle);
	Battle = InBattle;
}

void UCA_BattlePhase::Begin(const FSimpleDelegate& OnFinished)
{
	if (!ensure(!bRunning))
	{
		return;
	}
	bRunning = true;
	FinishedDelegate = OnFinished;
	OnBegin();
}

void UCA_BattlePhase::Finish()
{
	if (!bRunning)
	{
		return;
	}
	bRunning = false;
	const FSimpleDelegate Delegate = MoveTemp(FinishedDelegate);
	FinishedDelegate.Unbind();
	Delegate.ExecuteIfBound();
}

void UCA_BattlePhase::Shutdown()
{
	bRunning = false;
	FinishedDelegate.Unbind();
}