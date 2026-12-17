// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"

#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleDefinition.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleDeveloperSettings.h"
#include "Grid/GridInstance.h"

DEFINE_LOG_CATEGORY(LogBattleDebug);


bool UCA_BattleManager::CreateBattle(const TArray<ACA_Battler*>& Battlers, AGridInstance* Grid,
	const UCA_BattleDefinition* Definition, int32 Seed, const TMap<ACA_Battler*, FIntPoint>& SpawnTiles)
{
	if (!ensureMsgf(IsValid(Grid), TEXT("UCA_BattleManager::CreateBattle(): Grid is invalid.")))
	{
		return false;
	}

	if (!ensureMsgf(!Battlers.IsEmpty(), TEXT("UCA_BattleManager::CreateBattle(): List of battlers is empty.")))
	{
		return false;
	}

	if (CurrentBattle)
	{
		UE_LOG(LogBattleDebug, Warning, TEXT("%s: a battle is already running."), *GetNameSafe(this));
		return false;
	}

	const UCA_BattleDefinition* const ResolvedDefinition = ResolveDefinition(Definition);
	if (!ensureMsgf(ResolvedDefinition, TEXT("%s::CreateBattle(): no battle definition (none given and no project default)."), *GetNameSafe(this)))
	{
		return false;
	}

	UCA_Battle* Battle = NewObject<UCA_Battle>(this);
	if (!Battle->InitBattle(Grid))
	{
		return false;
	}

	CurrentBattle = Battle;
	BindBattle(*Battle);

	OnBattleCreated.Broadcast(Battle);
	Battle->StartBattle(Battlers, ResolvedDefinition, Seed, SpawnTiles);
	return true;
}

bool UCA_BattleManager::DestroyBattle()
{
	if (!CurrentBattle)
	{
		return false;
	}

	UCA_Battle* Battle = CurrentBattle;
	const bool bWasInAIPhase = Battle->IsAIPhaseActive();

	UnbindBattle(*Battle);
	Battle->AbortBattle();
	CurrentBattle = nullptr;

	if (bWasInAIPhase)
	{
		OnAIPhaseEnded.Broadcast();
	}
	OnCanEndCycleChanged.Broadcast(false);
	OnBattleDestroyed.Broadcast(Battle);
	return true;
}

void UCA_BattleManager::Deinitialize()
{
	DestroyBattle();
	Super::Deinitialize();
}

const UCA_BattleDefinition* UCA_BattleManager::ResolveDefinition(const UCA_BattleDefinition* Override) const
{
	if (IsValid(Override))
	{
		return Override;
	}

	return GetDefault<UCA_BattleDeveloperSettings>()->DefaultBattleDefinition.LoadSynchronous();
}

void UCA_BattleManager::BindBattle(UCA_Battle& Battle)
{
	Battle.OnCycleStarted.AddUObject(this, &UCA_BattleManager::InternalCycleStarted);
	Battle.OnBattlerTurnEnded.AddUObject(this, &UCA_BattleManager::InternalBattlerTurnEnded);
	Battle.OnBattleStarted.AddUObject(this, &UCA_BattleManager::InternalBattleStarted);
	Battle.OnBattleEnded.AddUObject(this, &UCA_BattleManager::InternalBattleEnded);
	Battle.OnBattlerAdded.AddUObject(this, &UCA_BattleManager::InternalBattlerAdded);
	Battle.OnBattlerMoved.AddUObject(this, &UCA_BattleManager::InternalBattlerMoved);
	Battle.OnBattlerRemoved.AddUObject(this, &UCA_BattleManager::InternalBattlerRemoved);
	Battle.OnAIPhaseStarted.AddUObject(this, &UCA_BattleManager::InternalAIPhaseStarted);
	Battle.OnAIPhaseEnded.AddUObject(this, &UCA_BattleManager::InternalAIPhaseEnded);
	Battle.OnAITurnStarted.AddUObject(this, &UCA_BattleManager::InternalAITurnStarted);
	Battle.OnCanEndCycleChanged.AddUObject(this, &UCA_BattleManager::InternalCanEndCycleChanged);
	Battle.OnConductorNextPushScheduled.AddUObject(this, &UCA_BattleManager::InternalContchouctorNextPushScheduled);
	Battle.OnConductorPushStateChanged.AddUObject(this, &UCA_BattleManager::InternalContchouctorPushStateChanged);
}

void UCA_BattleManager::UnbindBattle(UCA_Battle& Battle) const
{
	Battle.OnCycleStarted.RemoveAll(this);
	Battle.OnBattlerTurnEnded.RemoveAll(this);
	Battle.OnBattleStarted.RemoveAll(this);
	Battle.OnBattleEnded.RemoveAll(this);
	Battle.OnBattlerAdded.RemoveAll(this);
	Battle.OnBattlerMoved.RemoveAll(this);
	Battle.OnBattlerRemoved.RemoveAll(this);
	Battle.OnAIPhaseStarted.RemoveAll(this);
	Battle.OnAIPhaseEnded.RemoveAll(this);
	Battle.OnAITurnStarted.RemoveAll(this);
	Battle.OnCanEndCycleChanged.RemoveAll(this);
	Battle.OnConductorNextPushScheduled.RemoveAll(this);
	Battle.OnConductorPushStateChanged.RemoveAll(this);
}

void UCA_BattleManager::InternalCycleStarted(const int32 RoundIndex)
{
	OnCycleStarted.Broadcast(RoundIndex);
}

void UCA_BattleManager::InternalBattlerTurnEnded(ACA_Battler* Battler)
{
	// The battle evaluates its own end right after this broadcast.
	OnBattlerTurnEnded.Broadcast(Battler);
}

void UCA_BattleManager::InternalBattleStarted(UCA_Battle* Battle)
{
	OnBattleStarted.Broadcast(Battle);
}

void UCA_BattleManager::InternalBattleEnded(const ECA_BattleResult Result)
{
	OnBattleEnded.Broadcast(Result);
}

void UCA_BattleManager::InternalBattlerAdded(ACA_Battler* Battler, const FIntPoint& Index)
{
	OnBattlerAdded.Broadcast(Battler, Index);
}

void UCA_BattleManager::InternalBattlerMoved(const ACA_Battler* Battler, const FMovementResult& Result)
{
	OnBattlerMoved.Broadcast(Battler, Result);
}

void UCA_BattleManager::InternalBattlerRemoved(ACA_Battler* Battler)
{
	OnBattlerRemoved.Broadcast(Battler);
}

void UCA_BattleManager::InternalAIPhaseStarted()
{
	OnAIPhaseStarted.Broadcast();
}

void UCA_BattleManager::InternalAIPhaseEnded()
{
	OnAIPhaseEnded.Broadcast();
}

void UCA_BattleManager::InternalAITurnStarted(ACA_Monster* Monster)
{
	OnAITurnStarted.Broadcast(Monster);
}

void UCA_BattleManager::InternalCanEndCycleChanged(const bool bCanEndCycle)
{
	OnCanEndCycleChanged.Broadcast(bCanEndCycle);
}

void UCA_BattleManager::InternalContchouctorNextPushScheduled(const FIntPoint& Direction, const int32 CyclesRemaining)
{
	OnContchouctorNextPushScheduled.Broadcast(Direction, CyclesRemaining);
}

void UCA_BattleManager::InternalContchouctorPushStateChanged(const bool bInProgress)
{
	OnContchouctorPushStateChanged.Broadcast(bInProgress);
}