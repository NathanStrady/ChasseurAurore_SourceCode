// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_BattleManager/CA_BattleContext.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerTags.h"
#include "Grid/GridInstance.h"

TArray<TObjectPtr<ACA_Battler>> FCA_BattleContext::GetAvailableBattlers() const
{
	TArray<TObjectPtr<ACA_Battler>> Result;
	Result.Reserve(ActiveBattlers.Num());
	for (ACA_Battler* Battler : ActiveBattlers)
	{
		if (CanBattlerAct(Battler))
		{
			Result.Add(Battler);
		}
	}
	return Result;
}


bool FCA_BattleContext::IsCycleCompleted() const
{
	for (const TObjectPtr<ACA_Battler>& Battler : ActiveBattlers)
	{
		if (CanBattlerAct(Battler))
		{
			return false;
		}
	}
	return true;
}

int32 FCA_BattleContext::CountBattlersOfTeam(const FGameplayTag& Team) const
{
	int32 Count = 0;
	for (const auto& Battler : ActiveBattlers)
	{
		if (Battler->GetBattlerType().MatchesTag(Team))
		{
			Count++;
		}
	}
	
	return Count;
}

bool FCA_BattleContext::CanBattlerAct(const ACA_Battler* Battler) const
{
	if (!ensureMsgf(IsValid(Battler), TEXT("FCA_BattleContext::CanBattlerAct(): Battler is invalid.")))
	{
		return false;
	}
	
	return ActiveBattlers.Contains(Battler) 
	&& Battler->GetBattlerType().MatchesTag(CA_BattlerTags::Battler_Type_Survivor) 
	&& !BattlersWhoActed.Contains(Battler);
}

bool FCA_BattleContext::MarkBattlerActed(const ACA_Battler* Battler)
{
	if (!CanBattlerAct(Battler))
	{
		return false;
	}

	BattlersWhoActed.Add(Battler);
	return true;
}

bool FCA_BattleContext::SetBattlerInGrid(ACA_Battler* Battler, const FIntPoint& Index) const
{
	checkf(BattleGrid, TEXT("FCA_BattleContext::CreateBattle(): Grid is invalid."))
	if (Battler->Index == Index)
	{
		UE_LOG(LogBattleDebug, Verbose, TEXT("FCA_BattleContext::SetBattlerIndexOnGrid() : %s is already on tile (%d, %d)."),
			*GetNameSafe(Battler), Index.X, Index.Y);
			return false;
	}
	
	FVector Location;
	if (!BattleGrid->GetTileWorldLocationFromIndexPosition(Index, Location))
	{
		UE_LOG(LogBattleDebug, Warning, TEXT("FCA_BattleContext::SetBattlerIndexOnGrid() : Tile (%d, %d) does not exist, %s was not moved."),
			Index.X, Index.Y, *GetNameSafe(Battler));
		return false;
	}
	
	const FTileData* const PreviousTile = BattleGrid->GetGridTileMap().Find(Battler->Index);
	if (PreviousTile && PreviousTile->GetActorOnTile() == Battler)
	{
		BattleGrid->SetActorOnTile(Battler->Index, nullptr);
	}
	
	UE_LOG(LogBattleDebug, Log, TEXT("FCA_BattleContext::SetBattlerIndexOnGrid() : Moving %s from (%d, %d) to (%d, %d) at %s."),
		*GetNameSafe(Battler), Battler->Index.X, Battler->Index.Y, Index.X, Index.Y, *Location.ToString());
	
	BattleGrid->SetActorOnTile(Index, Battler);
	Battler->Index = Index;
	return true;
}

void FCA_BattleContext::RemoveBattlerFromGrid(ACA_Battler* Battler) const
{
	checkf(BattleGrid, TEXT("FCA_BattleContext::RemoveBattlerFromGrid(): Grid is invalid."));
	const FTileData* Tile = BattleGrid->GetGridTileMap().Find(Battler->Index);
	if (Tile && Tile->GetActorOnTile() == Battler)
	{
		BattleGrid->SetActorOnTile(Battler->Index, nullptr);
	}
	
	UE_LOG(LogBattleDebug, Log, TEXT("FCA_BattleContext::RemoveBattlerFromGrid() : Removing %s from (%d, %d) from the grid."),
		*GetNameSafe(Battler), Battler->Index.X, Battler->Index.Y);
	
	Battler->Index = FIntPoint(INDEX_NONE, INDEX_NONE);
}

void FCA_BattleContext::StartCycle()
{
	BattlersMoveOrigins.Reset();
	BattlersWhoActed.Reset();
	++CycleIndex;
}

