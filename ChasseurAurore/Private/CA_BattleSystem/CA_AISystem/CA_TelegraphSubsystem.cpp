// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_AISystem/CA_TelegraphSubsystem.h"

#include "Grid/GridInstance.h"
#include "Grid/GridMeshInstance.h"

void UCA_TelegraphSubsystem::ShowTelegraph(const UObject* Owner, AGridInstance* GridInstance,
                                           const TArray<FIntPoint>& Tiles)
{
	ClearTelegraph(Owner);
	if (!Owner || !GridInstance || Tiles.Num() == 0) return;
	
	FOwnerTelegraph& Entry = TelegraphMap.Add(Owner);
	Entry.Grid = GridInstance;
	
	for (const FIntPoint& Tile : Tiles)
	{
		if (Entry.Tiles.Contains(Tile)) continue;
		Entry.Tiles.Add(Tile);
		
		int32& Count = TileRefCount.FindOrAdd(Tile);
		if (++Count == 1)
		{
			GridInstance->AddStateToTile(Tile, ETileState::EnemyTelegraph);
		}
	}
}

void UCA_TelegraphSubsystem::ClearTelegraph(const UObject* Owner)
{
	FOwnerTelegraph Entry;
	if (!Owner || !TelegraphMap.RemoveAndCopyValue(Owner, Entry)) { return; }

	AGridInstance* Grid = Entry.Grid.Get();
	for (const FIntPoint& Tile : Entry.Tiles)
	{
		int32* Count = TileRefCount.Find(Tile);
		if (!Count) { continue; }

		if (--(*Count) <= 0)
		{
			TileRefCount.Remove(Tile);
			if (Grid) { Grid->RemoveStateFromTile(Tile, ETileState::EnemyTelegraph); }
		}
	}
}
