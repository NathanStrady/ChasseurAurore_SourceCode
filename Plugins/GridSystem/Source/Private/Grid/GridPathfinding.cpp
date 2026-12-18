// Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/GridPathfinding.h"
#include "Grid/GridInstance.h"
#include "Utils/GridUtilities.h"


// Sets default values
AGridPathfinding::AGridPathfinding()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

void AGridPathfinding::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}


TArray<FTilePathData> AGridPathfinding::GetValidTileNeighbors(const FIntPoint& Index) const
{
	checkf(Grid, TEXT("AGridPathfinding::GetValidTileNeighbor(): Grid is invalid."))
	TArray<FTilePathData> Result;
	
	// We are looping through each neighbor index.
	for (const auto& NeighborIndex : GetNeighborIndexes(Index))
	{
		const FTileData* Data = Grid->GetGridTileMap().Find(NeighborIndex);
		
		// If the data is invalid or not walkable, we skip the current neighbor index.
		if (!Data || !Data->IsFree())
		{
			continue;
		}
		
		// We add the current neighbor in the result.
		Result.Add(FTilePathData(Data->Index, Index));
	}
	return Result;
}

bool AGridPathfinding::IsInputDataValid() const
{
	if (!Grid->IsTileWalkable(StartIndex)) 
		return false;
	
	if (bReturnReachableTiles)
		return true;
	
	return StartIndex != TargetIndex 
	&& (MaxPathLength < 0 || UGridUtilities::GetMinimumCostBetweenTwoTiles(StartIndex, TargetIndex) <= MaxPathLength)
	&& Grid->IsTileWalkable(TargetIndex) 
	&& Grid->IsTileFree(TargetIndex);
}

bool AGridPathfinding::FindPath(TArray<FIntPoint>& OutPath, const FIntPoint& Start, const FIntPoint& Target,
	const bool bReturnReachable, const int32 PathLength)
{
	// Base clear and data assignment
	StartIndex = Start;
	TargetIndex = Target;
	MaxPathLength = PathLength;
	bReturnReachableTiles = bReturnReachable;
	ClearGeneratedData();

	// Check if the input data is valid
	if (!IsInputDataValid())
	{
		return false;
	}

	// Discovering the first tile
	DiscoverTile(FTilePathData(StartIndex, 0, 0,
		UGridUtilities::GetMinimumCostBetweenTwoTiles(Start, Target, EGridMovementMode::Cardinal),
		FIntPoint(-999, -999)));
	
	// We search a path as long as the open list is not empty
	while (!OpenList.IsEmpty())
	{
		// If the analyzed next discover tile is true, it means that the current tile to be analyzed is the target tile to reach.
		if (AnalyzeNextDiscoverTile())
		{
			// The target has been found so we build the path.
			OutPath = BuildPath();
			
			// We return the closed list as the reachables tiles if it is asked.
			OnPathFounded.Broadcast(OutPath);
			return !OutPath.IsEmpty();
		}
	}
	
	// We return the reachable tiles that is the current closed list that we have computed during the find path function.
	if (bReturnReachableTiles)
	{
		OutPath = ClosedList.Array();
		OutPath.Remove(Start);
		return !OutPath.IsEmpty();
	}
		
	OutPath.Reset();
	return false;
}

void AGridPathfinding::ClearGeneratedData()
{
	PathfindingMap.Reset();
	OpenList.Reset();
	ClosedList.Reset();
	OnPathfindingDataCleared.Broadcast();
}


TArray<FIntPoint> AGridPathfinding::GetNeighborIndexes(const FIntPoint& Index) const
{
	return {
		FIntPoint(Index.X + 1, Index.Y),
		FIntPoint(Index.X, Index.Y + 1),
		FIntPoint(Index.X - 1, Index.Y),
		FIntPoint(Index.X, Index.Y - 1)
	};
}

void AGridPathfinding::DiscoverTile(const FTilePathData& TilePathData)
{
	PathfindingMap.Add(TilePathData.Index, TilePathData);
	InsertTileInOpenList(TilePathData);
	OnPathfindingDataUpdated.Broadcast(TilePathData.Index);
}

void AGridPathfinding::InsertTileInOpenList(const FTilePathData& TilePathData)
{
	OpenList.HeapPush(TilePathData, FTilePathDataPredicate());
}

bool AGridPathfinding::AnalyzeNextDiscoverTile()
{
	// Take the current discovered tile that have the lower total cost (if tied, the lower heuristic)
	OpenList.HeapPop(CurrentDiscoveredTile, FTilePathDataPredicate());
	
	// We have already treated this node so we can return here
	if (ClosedList.Contains(CurrentDiscoveredTile.Index))
	{
		return false;
	}
	
	// If the current tile is the target, we return true since we have found a path.
	if (!bReturnReachableTiles && CurrentDiscoveredTile.Index == TargetIndex)
	{
		return true;
	}
	
	// Add the current tile to the analyzed list 
	ClosedList.Add(CurrentDiscoveredTile.Index);
	
	// Loop through each neighbor for discovering them
	for (auto& Neighbor : GetValidTileNeighbors(CurrentDiscoveredTile.Index))
	{
		DiscoverNeighbor(Neighbor);
	}
	
	return false;
}

void AGridPathfinding::DiscoverNeighbor(const FTilePathData& Neighbor)
{
	// If the current neighbor is already treated, we skip it.
	if (ClosedList.Contains(Neighbor.Index))
	{
		return;
	}
	
	// We compute the possibly new cost from start.
	const int32 NewCostFromStart = CurrentDiscoveredTile.CostFromStart + Neighbor.CostToEnterTile;
	
	// Ignore the neighbor if the new cost from start is too far from the max path length
	if (MaxPathLength >= 0 && NewCostFromStart > MaxPathLength)
	{
		return;
	}
	
	FTilePathData* Known = PathfindingMap.Find(Neighbor.Index);
	const int32 Heuristic = bReturnReachableTiles ? 0
		: UGridUtilities::GetMinimumCostBetweenTwoTiles(Neighbor.Index, TargetIndex, EGridMovementMode::Cardinal);
	
	// If the neighbor is unknown, we add it to the newest discovered tile.
	if (!Known)
	{
		DiscoverTile(FTilePathData(Neighbor.Index, Neighbor.CostToEnterTile, NewCostFromStart,
			Heuristic, CurrentDiscoveredTile.Index));
		return;
	}

	// If the neighbor is known, maybe we are coming from a tile that has a better "cost from start" (g cost) than the previous one.
	// If it is the case, we update this neighbor in the list with his new values.
	if (NewCostFromStart < Known->CostFromStart)
	{
		Known->CostFromStart = NewCostFromStart;
		Known->MinimumCostToTarget = Heuristic;
		Known->PreviousIndex = CurrentDiscoveredTile.Index;
		OpenList.HeapPush(*Known, FTilePathDataPredicate());
	}
}


TArray<FIntPoint> AGridPathfinding::BuildPath() const
{
	TArray<FIntPoint> Path;
	FIntPoint CurrentIndex = TargetIndex;
	
	// We are looping in the inverted path as long we didn't have hit the starting point.
	while (CurrentIndex != StartIndex)
	{
		// We are finding the data in the map.
		const FTilePathData* Data = PathfindingMap.Find(CurrentIndex);
		if (!ensureMsgf(Data, TEXT("AGridPathfinding::BuildPath(): Impossible to find the data in the map.")))
		{
			return  {};
		}
		
		// Add the current index in the inverted path
		Path.Add(CurrentIndex);
		
		// We're getting the next index in the inverted path.
		CurrentIndex = Data->PreviousIndex;
	}
	
	// Reverse the inverted path to have the path in the correct order. (Do not include the starting index, it will be determined by the selection)
	Algo::Reverse(Path);
	return Path;
}



