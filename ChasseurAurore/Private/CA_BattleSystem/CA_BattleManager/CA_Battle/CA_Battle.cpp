#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"

#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase_Abyss.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleDefinition.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleDeveloperSettings.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase_Contchouctor.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase_Player.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerTags.h"
#include "CA_BattleSystem/CA_Battler/CA_Monster.h"
#include "Grid/GridInstance.h"
#include "Utils/GridPathUtils.h"


// ---------------------------------------------------------------------------
// Setup
// ---------------------------------------------------------------------------

bool UCA_Battle::InitBattle(AGridInstance* Grid)
{
	check(Grid);
	Context = FCA_BattleContext();
	Context.BattleGrid = Grid;
	Context.BattleGrid->OnGridGenerated.AddDynamic(this, &UCA_Battle::InternalOnGridGenerated);
	Context.BattleGrid->OnTileDataUpdated.AddDynamic(this, &UCA_Battle::InternalOnTileDataUpdated);
	return true;
}

void UCA_Battle::InitPhases(const int32 Seed)
{
	ShutdownPhases();

	Conductor = NewObject<UCA_BattlePhase_Contchouctor>(this);
	Abyss = NewObject<UCA_BattlePhase_Abyss>(this);
	PlayerPhase = NewObject<UCA_BattlePhase_Player>(this);

	Phases = { Conductor, Abyss, PlayerPhase };
	Phases.Sort([](const UCA_BattlePhase& A, const UCA_BattlePhase& B)
	{
		return A.GetPriority() > B.GetPriority();
	});

	for (UCA_BattlePhase* Phase : Phases)
	{
		Phase->Initialize(this);
	}

	OnConductorCreated.Broadcast(Conductor);
	Conductor->OnPushStateChanged.AddUObject(this, &UCA_Battle::InternalOnPushStateChanged);
	Conductor->OnNextPushScheduled.AddUObject(this, &UCA_Battle::InternalOnNextPushScheduled);
	Conductor->OnAllBattlersPushed.AddUObject(this, &UCA_Battle::InternalOnAllBattlersPushed);
	Conductor->Setup(Definition ? Definition->ContchouctorSettings : nullptr, Seed);
}

void UCA_Battle::ShutdownPhases()
{
	for (UCA_BattlePhase* Phase : Phases)
	{
		if (Phase)
		{
			Phase->Shutdown();
		}
	}
	CurrentPhase = ECA_BattlePhase::None;
	UpdateCanEndCycle();
}

void UCA_Battle::StartBattle(const TArray<ACA_Battler*>& Battlers, const UCA_BattleDefinition* InDefinition, int32 Seed,
	const TMap<ACA_Battler*, FIntPoint>& SpawnTiles)
{
	if (!ensureMsgf(!SpawnTiles.IsEmpty(), TEXT("UCA_Battle::StartBattle(): SpawnTiles is empty.")))
	{
		return;
	}

	const UCA_BattleDeveloperSettings* const Settings = GetDefault<UCA_BattleDeveloperSettings>();

	CollisionEffect = Settings->CollisionEffect.LoadSynchronous();
	Definition = InDefinition;
	InitPhases(Seed);

	for (ACA_Battler* const Battler : Battlers)
	{
		const FIntPoint* const Tile = SpawnTiles.Find(Battler);
		if (!Tile)
		{
			UE_LOG(LogBattleDebug, Warning, TEXT("UCA_Battle::StartBattle() : No spawn tile provided for %s, battler skipped."),
			   *GetNameSafe(Battler));
			continue;
		}

		const bool bIsSurvivor = Battler->GetBattlerType().MatchesTag(CA_BattlerTags::Battler_Type_Survivor);
		Battler->SetFacingRight(bIsSurvivor);

		if (!AddBattlerInCombat(Battler, *Tile - 1))
		{
			UE_LOG(LogBattleDebug, Warning, TEXT("UCA_Battle::StartBattle() : Unable to place %s on tile (%d, %d)."),
			   *GetNameSafe(Battler), Tile->X - 1, Tile->Y - 1);
		}
	}

	bBattleActive = true;
	OnBattleStarted.Broadcast(this);
	StartCycle();
}

// ---------------------------------------------------------------------------
// Phase flow
// ---------------------------------------------------------------------------

void UCA_Battle::StartCycle()
{
	if (!bBattleActive)
	{
		return;
	}

	Context.StartCycle();
	OnCycleStarted.Broadcast(Context.GetCycleIndex());

	// Guards against an endless StartCycle/EndCycle recursion.
	if (!FindNextPhase())
	{
		EvaluateEnd();
		ensureMsgf(!bBattleActive, TEXT("%s::StartCycle(): no phase can run."), *GetNameSafe(this));
		return;
	}
	RunNextPhase();
}



UCA_BattlePhase* UCA_Battle::FindNextPhase() const
{
	for (UCA_BattlePhase* Phase : Phases)
	{
		if (Phase->WantsToRun())
		{
			return Phase;
		}
	}
	return nullptr;
}

void UCA_Battle::RunNextPhase()
{
	if (!bBattleActive)
	{
		return;
	}

	UCA_BattlePhase* Phase = FindNextPhase();
	if (!Phase)
	{
		EndCycle();
		return;
	}

	CurrentPhase = Phase->GetType();
	OnPhaseStarted.Broadcast(CurrentPhase);
	if (CurrentPhase == ECA_BattlePhase::Abyss)
	{
		OnAIPhaseStarted.Broadcast();
	}
	Phase->Begin(FSimpleDelegate::CreateUObject(this, &ThisClass::InternalOnPhaseFinished));
	// After Begin, so a listener can call RequestEndCycle right away.
	UpdateCanEndCycle();
}

void UCA_Battle::InternalOnPhaseFinished()
{
	const ECA_BattlePhase Finished = CurrentPhase;
	CurrentPhase = ECA_BattlePhase::None;
	UpdateCanEndCycle();

	OnPhaseEnded.Broadcast(Finished);
	if (Finished == ECA_BattlePhase::Abyss)
	{
		//Context.GridCommandHistory.Reset();
		OnAIPhaseEnded.Broadcast();
	}

	EvaluateEnd();
	RunNextPhase();
}

void UCA_Battle::EndCycle()
{
	for (UCA_BattlePhase* Phase : Phases)
	{
		Phase->OnCycleEnded();
	}
	StartCycle();
}

bool UCA_Battle::CanEndCycle() const
{
	return bBattleActive && CurrentPhase == ECA_BattlePhase::Player && PlayerPhase && PlayerPhase->IsRunning();
}

bool UCA_Battle::RequestEndCycle()
{
	if (!CanEndCycle())
	{
		return false;
	}

	//Context.GridCommandHistory.Reset();
	int32 TickMonster = 0;
	for (const auto& Battler : GetAvailableBattlers())
	{
		if (Battler->GetBattlerType() == CA_BattlerTags::Battler_Type_Survivor)
		{
			++TickMonster;
		}
	}

	Abyss->NotifyEndCycle(TickMonster);
	EndCycle();
	return true;
}

bool UCA_Battle::RequestEndBattlerTurn(ACA_Battler* Battler)
{
	if (!CanEndBattlerTurn(Battler))
	{
		return false;
	}

	EndBattlerTurn(Battler);
	return true;
}

void UCA_Battle::UpdateCanEndCycle()
{
	const bool bCanEndCycle = CanEndCycle();
	if (bCanEndCycle != bCanEndCycleCached)
	{
		bCanEndCycleCached = bCanEndCycle;
		OnCanEndCycleChanged.Broadcast(bCanEndCycle);
	}
}

void UCA_Battle::EndBattlerTurn(ACA_Battler* Battler)
{
	if (!bBattleActive || CurrentPhase != ECA_BattlePhase::Player || !IsInCombat(Battler))
	{
		return;
	}

	if (!Context.MarkBattlerActed(Battler))
	{
		return;
	}

	// A resolved action cannot be undone: it advanced the Abyss counters.
	Context.GridCommandHistory.Reset();
	OnBattlerTurnEnded.Broadcast(Battler);

	EvaluateEnd();
	if (!bBattleActive)
	{
		return;
	}

	Abyss->NotifyPlayerAction();
	if (Abyss->WantsToRun() || !PlayerPhase->WantsToRun())
	{
		PlayerPhase->Yield();
	}
}

// ---------------------------------------------------------------------------
// Battlers and movement
// ---------------------------------------------------------------------------

bool UCA_Battle::AddBattlerInCombat(ACA_Battler* Battler, const FIntPoint& Index)
{
	if (!IsValid(Battler) || !Context.SetBattlerInGrid(Battler, Index))
	{
		return false;
	}

	Context.ActiveBattlers.Add(Battler);

	if (ACA_Monster* Monster = Cast<ACA_Monster>(Battler))
	{
		Monster->BindToBattle(this);
		JoinOrder.FindOrAdd(Monster, NextJoinOrder++);
	}

	OnBattlerAdded.Broadcast(Battler, Index);
	return true;
}

bool UCA_Battle::RemoveBattlerFromCombat(ACA_Battler* Battler)
{
	if (!IsValid(Battler) || Context.ActiveBattlers.Remove(Battler) == 0)
	{
		return false;
	}

	// Nathan Strady : Maybe we will change it's state only, but for now we can just removing it from the grid.
	Context.BattlersMoveOrigins.Remove(Battler);
	Context.RemoveBattlerFromGrid(Battler);
	OnBattlerRemoved.Broadcast(Battler);

	if (ACA_Monster* Monster = Cast<ACA_Monster>(Battler))
	{
		Monster->UnbindFromBattle();
	}

	if (bBattleActive && CurrentPhase == ECA_BattlePhase::Player && !PlayerPhase->WantsToRun())
	{
		PlayerPhase->Yield();
	}
	return true;
}

int32 UCA_Battle::GetJoinOrder(const ACA_Battler* Battler) const
{
	const int32* Order = JoinOrder.Find(Battler);
	return Order ? *Order : MAX_int32;
}

bool UCA_Battle::ApplyBattlerMovement(ACA_Battler* Battler, const FMovementResult& Movement) const
{
	if (!Context.ActiveBattlers.Contains(Battler))
	{
		return false;
	}

	if (!Movement.ValidPath.IsEmpty() && !Context.SetBattlerInGrid(Battler, Movement.ValidPath.Last()))
	{
		return false;
	}

	OnBattlerMoved.Broadcast(Battler, Movement);
	return true;
}

bool UCA_Battle::MoveBattlerInCombat(ACA_Battler* Battler, const TArray<FIntPoint>& Path)
{
	if (!bBattleActive || !IsValid(Battler) || Path.IsEmpty() || IsPushInProgress())
	{
		return false;
	}

	const bool bIsSurvivor = Battler->GetBattlerType().MatchesTag(CA_BattlerTags::Battler_Type_Survivor);
	if (bIsSurvivor && (HasBattlerMoved(Battler) || !CanBattlerAct(Battler)))
	{
		return false;
	}

	FMovementResult Movement;
	Movement.MovementType = EGridMovementType::Walk;
	Movement.ValidPath = Path;

	Context.BattlersMoveOrigins.Add(Battler, Battler->GetIndex());

	if (!ApplyBattlerMovement(Battler, Movement))
	{
		Context.BattlersMoveOrigins.Remove(Battler);
		return false;
	}
	return true;
}

bool UCA_Battle::CancelBattlerMove(ACA_Battler* Battler)
{
	if (!bBattleActive || !IsValid(Battler) || IsPushInProgress() || !CanBattlerAct(Battler))
	{
		return false;
	}

	FIntPoint Origin;
	if (!Context.BattlersMoveOrigins.RemoveAndCopyValue(Battler, Origin))
	{
		return false;
	}

	FMovementResult Movement;
	Movement.MovementType = EGridMovementType::Teleport;
	Movement.ValidPath = { Origin };

	if (!ApplyBattlerMovement(Battler, Movement))
	{
		Context.BattlersMoveOrigins.Add(Battler, Origin);
		return false;
	}
	return true;
}

// ---------------------------------------------------------------------------
// Push
// ---------------------------------------------------------------------------

bool UCA_Battle::PushBattlerInCombat(ACA_Battler* Battler, const FIntPoint& Direction, const int32 Power, FMovementResult& OutMovementResult)
{
	OutMovementResult = {};
	OutMovementResult.MovementType = EGridMovementType::Push;

	if (!IsValid(Battler) || !Context.ActiveBattlers.Contains(Battler) || Power <= 0)
	{
		return false;
	}

	TArray<FIntPoint> PushPath;
	if (!UGridPathUtils::BuildStraightPath(Battler->GetIndex(), Direction, Power, PushPath))
	{
		return false;
	}

	for (const FIntPoint& Index : PushPath)
	{
		const FTileData* const Data = Context.BattleGrid->GetGridTileMap().Find(Index);
		if (!Data || Data->IsOccupied() || !Data->IsTileTypeWalkable())
		{
			OutMovementResult.bWasBlocked = true;
			OutMovementResult.ImpactLocation = Index;
			break;
		}
		OutMovementResult.ValidPath.Add(Index);
	}

	return ApplyBattlerMovement(Battler, OutMovementResult);
}

bool UCA_Battle::PushAllBattlerInCombatInOneDirection(const FIntPoint& Direction, const int32 Power,
	TMap<ACA_Battler*, FMovementResult>& OutMovementResults)
{
	OutMovementResults.Reset();

	if (Power <= 0 || Direction == FIntPoint::ZeroValue)
	{
		return false;
	}

	// Copy of the active battlers list.
	TArray<ACA_Battler*> Battlers;
	Battlers.Reserve(Context.GetActiveBattlers().Num());
	for (ACA_Battler* const Battler : Context.GetActiveBattlers())
	{
		if (IsValid(Battler))
		{
			Battlers.Add(Battler);
		}
	}

	// Furthest units along the push direction move first and free their tiles for the ones behind.
	Battlers.Sort([&Direction](const ACA_Battler& A, const ACA_Battler& B)
	{
		const int32 A_Dist = UGridUtilities::GetProjectionOnDirection(A.GetIndex(), Direction);
		const int32 B_Dist = UGridUtilities::GetProjectionOnDirection(B.GetIndex(), Direction);
		return A_Dist > B_Dist;
	});

	// Reset the move origins for every battler before pushing everyone
	Context.BattlersMoveOrigins.Reset();
	//Context.GridCommandHistory.Reset();

	for (ACA_Battler* Battler : Battlers)
	{
		FMovementResult Result;
		if (!PushBattlerInCombat(Battler, Direction, Power, Result))
		{
			continue;
		}
		OutMovementResults.Add(Battler, MoveTemp(Result));
	}

	return !OutMovementResults.IsEmpty();
}

void UCA_Battle::ResolvePushCollision(ACA_Battler* PushedBattler, const FMovementResult& Result,
	TSubclassOf<UCA_GameEffect> Effect) const
{
	if (!IsValid(PushedBattler) || !Result.bWasBlocked)
	{
		return;
	}

	ApplyCollisionEffect(PushedBattler, Effect);
}

void UCA_Battle::ApplyCollisionEffect(const ACA_Battler* Target, TSubclassOf<UCA_GameEffect> EffectClass) const
{
	if (!EffectClass)
	{
		return;
	}

	if (UCA_AbilitySystemComponent* const ASC = Target->GetAbilitySystemComponent())
	{
		ASC->BP_ApplyGameEffectToTarget(EffectClass, ASC);
	}
}

void UCA_Battle::InternalOnPushStateChanged(bool bInProgress)
{
	OnConductorPushStateChanged.Broadcast(bInProgress);
}

void UCA_Battle::InternalOnNextPushScheduled(const FIntPoint& Direction, const int32 CyclesRemaining)
{
	OnConductorNextPushScheduled.Broadcast(Direction, CyclesRemaining);
}

void UCA_Battle::InternalOnAllBattlersPushed(const FIntPoint& Direction, const TMap<ACA_Battler*, FMovementResult>& Results)
{
	for (const TPair<ACA_Battler*, FMovementResult>& Pair : Results)
	{
		if (!Pair.Key)
		{
			continue;
		}

		ResolvePushCollision(Pair.Key, Pair.Value, CollisionEffect);

		// Rewrite it later.
		Pair.Key->UpdateHealth();
	}

	EvaluateEnd();
}

// ---------------------------------------------------------------------------
// End of battle and grid events
// ---------------------------------------------------------------------------

void UCA_Battle::EvaluateEnd()
{
	if (!Context.HasBattlerOfTeam(CA_BattlerTags::Battler_Type_Monster))
	{
		EndBattle(ECA_BattleResult::Victory);
		return;
	}

	if (!Context.HasBattlerOfTeam(CA_BattlerTags::Battler_Type_Survivor))
	{
		EndBattle(ECA_BattleResult::Defeat);
	}
}

void UCA_Battle::EndBattle(const ECA_BattleResult Result)
{
	if (!bBattleActive)
	{
		return;
	}

	const bool bWasInAIPhase = IsAIPhaseActive();
	AbortBattle();
	if (bWasInAIPhase)
	{
		OnAIPhaseEnded.Broadcast();
	}
	OnBattleEnded.Broadcast(Result);
}

void UCA_Battle::AbortBattle()
{
	bBattleActive = false;

	if (IsValid(Context.BattleGrid))
	{
		Context.BattleGrid->OnGridGenerated.RemoveDynamic(this, &UCA_Battle::InternalOnGridGenerated);
		Context.BattleGrid->OnTileDataUpdated.RemoveDynamic(this, &UCA_Battle::InternalOnTileDataUpdated);
	}
	ShutdownPhases();
}

// TODO Nathan Strady : Fix the regeneration for the battlers
void UCA_Battle::InternalOnGridGenerated()
{
	const TSet<TObjectPtr<ACA_Battler>> BattlerInCombat = Context.ActiveBattlers;
	for (const auto& Battler : BattlerInCombat)
	{
		if (!IsValid(Battler))
		{
			continue;
		}

		if (Context.BattleGrid->IsTileWalkable(Battler->GetIndex()))
		{
			Context.BattleGrid->SetActorOnTile(Battler->GetIndex(), Battler);
		}
		else
		{
			RemoveBattlerFromCombat(Battler);
		}
	}
}

void UCA_Battle::InternalOnTileDataUpdated(const FIntPoint& Index)
{
	const TSet<TObjectPtr<ACA_Battler>> BattlerInCombat = Context.ActiveBattlers;
	for (ACA_Battler* Battler : BattlerInCombat)
	{
		if (!IsValid(Battler) || Battler->GetIndex() != Index)
		{
			continue;
		}

		if (!Context.BattleGrid->IsTileWalkable(Battler->GetIndex()))
		{
			RemoveBattlerFromCombat(Battler);
		}
		break;
	}
}