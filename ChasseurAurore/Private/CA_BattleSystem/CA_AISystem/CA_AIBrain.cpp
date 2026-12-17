// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_BattleSystem/CA_AISystem/CA_AIBrain.h"

#include "CA_BattleSystem/CA_Abilities/CA_BaseGameAbility.h"
#include "CA_BattleSystem/CA_Abilities/CA_GridAbility.h"
#include "CA_BattleSystem/CA_Abilities/CA_SkillGridAbility.h"
#include "CA_BattleSystem/CA_AbilitySystemComponent/CA_BaseAbilitySystemComponent.h"
#include "CA_BattleSystem/CA_AISystem/CA_AIConsideration.h"
#include "CA_BattleSystem/CA_AISystem/CA_AIProfile.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleContext.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerTags.h"
#include "CA_BattleSystem/CA_Battler/CA_Monster.h"
#include "Grid/GridPathfinding.h"
#include "Grid/GridInstance.h"
#include "Spell/SpellPatternUtilities.h"
#include "Algo/Reverse.h"
#include "TimerManager.h"
#include "CA_BattleSystem/CA_AISystem/CA_TelegraphSubsystem.h"

void UCA_AIBrain::BeginTurn(const FCA_AIContext& InContext)
{
	Context = InContext;
	ActionsDone = 0;
	UsedAbilities.Reset();
	PendingAbilityClass = nullptr;
	
	if (LockedTelegraph.IsSet())
	{
		ExecuteTelegraph();
		return;
	}
	
	StepDecision();
}

FCA_AIContext UCA_AIBrain::BuildContext(const FCA_BattleContext& InContext) const
{
	FCA_AIContext Ctx;
	Ctx.Self = Cast<ACA_Monster>(GetOwner());
	Ctx.GridInstance = InContext.GetBattleGrid();

	for (ACA_Battler* Battler : InContext.GetActiveBattlers())
	{
		if (!Battler || Battler == Ctx.Self /*|| Battler->IsDead()*/) { continue; }   // TODO: "dead" check
		
		if (Battler->GetBattlerType() == CA_BattlerTags::Battler_Type_Monster) { Ctx.Allies.Add(Battler); }
		else                                           { Ctx.Enemies.Add(Battler); }
	}
	return Ctx;
}

bool UCA_AIBrain::PlanTelegraph(const FCA_AIContext& InContext)
{
	ClearTelegraph();
	
	Context = InContext;
	UsedAbilities.Reset();
	if (!Profile || !Context.Self || !Context.GridInstance) return false;
	
	RefreshContext();
	
	FCA_AICandidate Best;
	Best.Score = Profile->MinScoreToAct;
	bool bFound = false;
	
	TArray<FCA_AICandidate> Candidates;
	for (const FCA_AIActionScorer& Scorer : Profile->Scorers)
	{
		if (Scorer.Targeting != ECA_AITargeting::Enemy) continue;
		
		UCA_GridAbility* Ability = FindUsableAbility(Scorer.AbilityClass);
		if (!Ability) continue;
		
		Candidates.Reset();
		GenerateCandidates(Ability, Scorer.Targeting, Candidates);
		
		for (FCA_AICandidate& Candidate : Candidates)
		{
			Candidate.Score = ScoreCandidate(Candidate, Scorer);
			if (Candidate.Score > Best.Score) 
			{ 
				Best = Candidate; 
				bFound = true; 
			}
		}
	}
	
	if (!bFound) return false;
	
	LockedTelegraph.AbilityClass = Best.Ability->GetClass();
	LockedTelegraph.TargetTile = Best.DestinationTile;
	LockedTelegraph.ZoneTiles = ComputeZoneTiles(Best.Ability, Context.Self->GetIndex(), Best.DestinationTile);
	
	if (UCA_TelegraphSubsystem* Telegraphs = GetWorld()->GetSubsystem<UCA_TelegraphSubsystem>())
	{
		Telegraphs->ShowTelegraph(this, Context.GridInstance, LockedTelegraph.ZoneTiles);
	}
	return true;
}

void UCA_AIBrain::ClearTelegraph()
{
	LockedTelegraph.Reset();
	if (UWorld* World = GetWorld())
	{
		if (UCA_TelegraphSubsystem* Telegraphs = World->GetSubsystem<UCA_TelegraphSubsystem>())
		{
			Telegraphs->ClearTelegraph(this);
		}
	}
}

void UCA_AIBrain::StepDecision()
{
	if (++ActionsDone > MaxActionsPerTurn) { FinishTurn(); return;}
	if (!Profile || !Context.Self || !Context.GridInstance) { FinishTurn(); return; }
	
	RefreshContext();
	
	FCA_AICandidate Best;
	Best.Score = Profile->MinScoreToAct;
	bool bFound = false;
	
	TArray<FCA_AICandidate> Candidates;
	for (const FCA_AIActionScorer& Scorer : Profile->Scorers)
	{
		UCA_GridAbility* Ability = FindUsableAbility(Scorer.AbilityClass);
		if (!Ability) continue;
		
		if (Scorer.Targeting == ECA_AITargeting::Enemy) continue;
		
		Candidates.Reset();
		GenerateCandidates(Ability, Scorer.Targeting, Candidates);
		
		for (FCA_AICandidate& Candidate : Candidates)
		{
			Candidate.Score = ScoreCandidate(Candidate, Scorer);
			if (Candidate.Score > Best.Score) { Best = Candidate; bFound = true; }
		}
	}
	
	if (!bFound) { FinishTurn(); return; }
	Execute(Best);
}

void UCA_AIBrain::GenerateCandidates(UCA_GridAbility* Ability, ECA_AITargeting Targeting,
	TArray<FCA_AICandidate>& OutCandidates) const
{
	const FIntPoint SelfTile = Context.Self->GetIndex();

	switch (Targeting)
	{
	case ECA_AITargeting::Move:
		{
			FCA_AICandidate Stay;
			Stay.Ability = Ability;
			Stay.DestinationTile = SelfTile;
			Stay.bIsStay = true;
			OutCandidates.Add(Stay);
			
			for (const TPair<FIntPoint, FTilePathData>& Pair : Context.Reachable)
			{
				if (Pair.Key == SelfTile) { continue; }

				FCA_AICandidate Candidate;
				Candidate.Ability = Ability;
				Candidate.DestinationTile = Pair.Key;
				Candidate.PathCost = Pair.Value.GetCostFromStart();
				OutCandidates.Add(Candidate);
			}
			break;
		}

	case ECA_AITargeting::Enemy:
	case ECA_AITargeting::Ally:
		{
			const UCA_SkillGridAbility* Skill = Cast<UCA_SkillGridAbility>(Ability);
			if (!Skill)
			{
				UE_LOG(LogTemp, Warning, TEXT("AI: %s is not a UCA_SkillGridAbility, no range data."), *GetNameSafe(Ability));
				break;
			}

			const TArray<TObjectPtr<ACA_Battler>>& Pool =
				(Targeting == ECA_AITargeting::Enemy) ? Context.Enemies : Context.Allies;

			TArray<ACA_Battler*> Targets;
			GetTargetsInRange(Skill, SelfTile, Pool, Targets);

			for (ACA_Battler* Target : Targets)
			{
				FCA_AICandidate Candidate;
				Candidate.Ability = Ability;
				Candidate.Target = Target;
				Candidate.DestinationTile = Target->GetIndex();
				OutCandidates.Add(Candidate);
			}
			break;
		}

	case ECA_AITargeting::Self:
		{
			FCA_AICandidate Candidate;
			Candidate.Ability = Ability;
			Candidate.Target = Context.Self;
			Candidate.DestinationTile = SelfTile;
			OutCandidates.Add(Candidate);
			break;
		}
	}
}

float UCA_AIBrain::ScoreCandidate(const FCA_AICandidate& Candidate, const FCA_AIActionScorer& Scorer) const
{
	float Score = Scorer.Weight;
	const int32 N = Scorer.Considerations.Num();
	if (N == 0) { return Score; }
	
	const float ModFactor = 1.f - 1.f / N;
	for (const UCA_AIConsideration* Cons : Scorer.Considerations)
	{
		float S = Cons->Evaluate(Context, Candidate);
		S += (1.f - S) * ModFactor * S;
		Score *= S;
		if (Score <= 0.f ) { return 0.f; }
	}
	return Score;
}

void UCA_AIBrain::ClearAbilityBinding()
{
	if (UCA_AbilitySystemComponent* ASC = Context.Self ? Context.Self->GetAbilitySystemComponent() : nullptr)
	{
		ASC->OnAnyAbilityEnded.Remove(EndedHandle);
	}
	EndedHandle.Reset();
}

void UCA_AIBrain::Execute(const FCA_AICandidate& Candidate)
{
	if (Candidate.bIsStay) { FinishTurn(); return; }

	UE_LOG(LogTemp, Warning, TEXT("%p"), Context.Self->GetAbilitySystemComponent())
	
	UCA_AbilitySystemComponent* ASC = Context.Self->GetAbilitySystemComponent();
	if (!Context.Self->GetAbilitySystemComponent() || !Candidate.Ability) { FinishTurn(); return; }

	const TSubclassOf<UCA_GameAbility> AbilityClass = Candidate.Ability->GetClass();

	FGridActionContext GridCtx = Context.GridActionContext;
	GridCtx.OriginTile    = Context.Self->GetIndex();
	GridCtx.SelectedTiles = { Candidate.DestinationTile };

	if (Candidate.ZoneTiles.Num() > 0)
	{
		GridCtx.SelectedTiles = Candidate.ZoneTiles;
	}
	else if (!Candidate.Target)
	{
		GridCtx.SelectedPath = BuildPathTo(Candidate.DestinationTile);
	}
	else
	{
		GridCtx.SelectedActor = Candidate.Target;
	}

	auto SkipAndRetry = [this, AbilityClass]()
	{
		UsedAbilities.Add(AbilityClass);
		GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UCA_AIBrain::StepDecision);
	};

	if (!Candidate.Ability->SetTargets(GridCtx))
	{
		UE_LOG(LogTemp, Warning, TEXT("AI: SetTargets rejected for %s"), *GetNameSafe(Candidate.Ability));
		SkipAndRetry();
		return;
	}

	PendingAbilityClass = AbilityClass;
	EndedHandle = ASC->OnAnyAbilityEnded.AddUObject(this, &UCA_AIBrain::HandleAbilityEnded);

	if (!ASC->TryActivateAbility(AbilityClass))
	{
		ClearAbilityBinding();
		PendingAbilityClass = nullptr;
		SkipAndRetry();
	}
}

void UCA_AIBrain::HandleAbilityEnded(UCA_GameAbility* Ability)
{
	if (!Ability || Ability->GetClass() != PendingAbilityClass) { return; }

	ClearAbilityBinding();
	UsedAbilities.Add(PendingAbilityClass);
	PendingAbilityClass = nullptr;
	
	GetWorld()->GetTimerManager().SetTimerForNextTick(this, &UCA_AIBrain::StepDecision);
}

void UCA_AIBrain::RefreshContext()
{
	auto IsGone = [](const TObjectPtr<ACA_Battler>& B) { return !IsValid(B) || B->GetCurrentHP() <= 0.f; };
	Context.Enemies.RemoveAll(IsGone);
	Context.Allies.RemoveAll(IsGone);

	ComputeReachableTiles();
}

void UCA_AIBrain::ComputeReachableTiles()
{
	Context.Reachable.Reset();
	
	const AGridPathfinding* Pathfinding = Context.GridInstance->GetGridPathfinding();
	if (!Pathfinding) { return; }
	
	const FIntPoint Start = Context.Self->GetIndex();
	const int32 Budget = Context.GridActionContext.MaxPathCost;
	
	struct FOpenTile { FIntPoint Index; int32 Cost; };
	auto ByCost = [](const FOpenTile& A, const FOpenTile& B) { return A.Cost < B.Cost; };
	TArray<FOpenTile> OpenTiles;
	
	Context.Reachable.Add(Start, FTilePathData(Start, 0, 0, 0, Start));
	OpenTiles.HeapPush({Start, 0}, ByCost);
	
	while (OpenTiles.Num() > 0)
	{
		FOpenTile Current;
		OpenTiles.HeapPop(Current, ByCost);
		
		if (Current.Cost > Context.Reachable[Current.Index].GetCostFromStart()) {continue;}
		
		for (const FTilePathData& Neighbor : Pathfinding->GetValidTileNeighbors(Current.Index))
		{
			const int32 EnterCost = Neighbor.GetCostToEnterTile();
			const int32 NewCost   = Current.Cost + EnterCost;
			if (NewCost > Budget) { continue; }

			const FTilePathData* Known = Context.Reachable.Find(Neighbor.GetIndex());
			if (Known && Known->GetCostFromStart() <= NewCost) { continue; }

			Context.Reachable.Add(Neighbor.GetIndex(),
				FTilePathData(Neighbor.GetIndex(), EnterCost, NewCost, 0, Current.Index));
			OpenTiles.HeapPush({ Neighbor.GetIndex(), NewCost }, ByCost);
		}
	}
}

TArray<FIntPoint> UCA_AIBrain::BuildPathTo(const FIntPoint& Destination) const
{
	TArray<FIntPoint> Path;
	const FIntPoint Start = Context.Self->GetIndex();

	for (FIntPoint Current = Destination; Current != Start; )
	{
		const FTilePathData* Node = Context.Reachable.Find(Current);
		if (!Node) { return {}; }          
		Path.Add(Current);
		Current = Node->GetPreviousIndex();
	}

	Path.Add(Start);
	Algo::Reverse(Path);
	return Path;
}

UCA_GridAbility* UCA_AIBrain::FindUsableAbility(TSubclassOf<UCA_GridAbility> AbilityClass) const
{
	if (!AbilityClass || UsedAbilities.Contains(AbilityClass)) { return nullptr; }
	
	UCA_AbilitySystemComponent* ASC = Context.Self ? Context.Self->GetAbilitySystemComponent() : nullptr;
	if (!ASC) { return nullptr; }
	
	UCA_GridAbility* Ability = Cast<UCA_GridAbility>(ASC->FindAbility(AbilityClass));
	
	if (!Ability || !Ability->CanActivateAbility()) { return nullptr; }
	return Ability;
}

/**
 * This function will check the range of the ability and check if there is 
 * valid targets in range. 
 * 
 * @param Ability The range of the selected ability
 * @param FromTile From where the ability is casted from
 * @param Pool All the available targets on the grid
 * @param OutTargets All the targets that are in the range of the ability
 */
void UCA_AIBrain::GetTargetsInRange(const UCA_SkillGridAbility* Ability, const FIntPoint& FromTile,
                                    const TArray<TObjectPtr<ACA_Battler>>& Pool, TArray<ACA_Battler*>& OutTargets) const
{
	if (!Ability || !Ability->HasCastData()) { return; }

	const FSpellRangeData_Cast CastData = Ability->GetCastData();
	TSet<FIntPoint> TilesInRange;

	if (CastData.Pattern == ESpellRangeData_Pattern::Ray)
	{
		// A ray only covers one direction: try all 4.
		static const FIntPoint Directions[] = { {1, 0}, {-1, 0}, {0, 1}, {0, -1} };
		for (const FIntPoint& Dir : Directions)
		{
			TilesInRange.Append(USpellPatternUtilities::GetTilesInGrid(Context.GridInstance, FromTile, CastData, Dir));
		}
	}
	else
	{
		TilesInRange.Append(USpellPatternUtilities::GetTilesInGrid(Context.GridInstance, FromTile, CastData, FIntPoint::ZeroValue));
	}
	
	for (ACA_Battler* Battler : Pool)
	{
		if (IsValid(Battler) && TilesInRange.Contains(Battler->GetIndex()))
		{
			OutTargets.Add(Battler);
		}
	}
}

bool UCA_AIBrain::CanUseAbility(TSubclassOf<UCA_GameAbility> Ability) const
{
	if (!Ability || UsedAbilities.Contains(Ability))
	{
		return false;
	}   // replace real cost / AP check later

	UCA_AbilitySystemComponent* ASC = Context.Self ? Context.Self->GetAbilitySystemComponent() : nullptr;
	return ASC && ASC->FindAbility(Ability) != nullptr;
}

void UCA_AIBrain::OnActionFinished()
{
	StepDecision();
}

void UCA_AIBrain::FinishTurn()
{
	OnTurnFinished.Broadcast();
}

void UCA_AIBrain::ExecuteTelegraph()
{
	++ActionsDone;
	RefreshContext();
	
	const FCA_AITelegraph Plan = LockedTelegraph;
	ClearTelegraph();
	
	FCA_AICandidate Candidate;
	Candidate.Ability = FindUsableAbility(Plan.AbilityClass);
	if (!Candidate.Ability)
	{
		StepDecision();
		return;
	}
	
	Candidate.DestinationTile = Plan.TargetTile;
	Candidate.ZoneTiles = Plan.ZoneTiles;
	Execute(Candidate);
}

TArray<FIntPoint> UCA_AIBrain::ComputeZoneTiles(const UCA_GridAbility* Ability, const FIntPoint& Origin,
	const FIntPoint& TargetTile) const
{
	if (const UCA_SkillGridAbility* Skill = Cast<UCA_SkillGridAbility>(Ability))
	{
		const FSpellRangeData_Cast AoeData = Skill->GetAoeData();
		if (AoeData.IsSet())
		{
			return USpellPatternUtilities::GetTilesInGrid(Context.GridInstance, TargetTile, AoeData, UGridUtilities::GetDirectionToTile(Origin, TargetTile));
		}
	}
	return {TargetTile};
}
