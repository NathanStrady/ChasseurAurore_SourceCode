// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/GridPathUtils.h"
#include "Grid/GridInstance.h"
#include "Grid/GridPathfinding.h"

bool UGridPathUtils::FindWalkPath(AGridInstance* Grid, const FIntPoint& From, const FIntPoint& To, int32 MaxPathLength,
                                  TArray<FIntPoint>& OutPath)
{
	AGridPathfinding* const Pathfinding = IsValid(Grid) ? Grid->GetGridPathfinding() : nullptr;
	if (!Pathfinding)
	{
		return false;
	}
	
	const bool bFound = Pathfinding->FindPath(OutPath, From, To, false, MaxPathLength);
	if (bFound && OutPath.Num() > 0 && OutPath[0] == From)
	{
		OutPath.RemoveAt(0);
	}

	return bFound && !OutPath.IsEmpty();
}

bool UGridPathUtils::BuildStraightPath(const FIntPoint& From, const FIntPoint& Dir, const int32 Length,
	TArray<FIntPoint>& OutPath)
{
	OutPath.Reset();
	
	const bool bValidDirection = (FMath::Abs(Dir.X) == 1 && Dir.Y == 0) || (Dir.X == 0 && FMath::Abs(Dir.Y) == 1);
	if (Length <= 0 || !bValidDirection)
	{
		return false;
	}
	
	for (int32 i = 1; i <= Length; ++i)
	{
		OutPath.Add(From + Dir * i);
	}
	
	return true;
}

