// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/GridActionSelectPath.h"
#include "Grid/GridInstance.h"
#include "Grid/GridMeshInstance.h"

UGridActionSelectPath::UGridActionSelectPath(FObjectInitializer const& ObjectInitializer) : Super(ObjectInitializer)
{
	bExecuteActionOnHover = false;
}

void UGridActionSelectPath::SetMaxPathLength(const int32 InMaxPathLength)
{
	MaxPathLength = InMaxPathLength;
	if (IsActive())
	{
		GenerateReachableTiles();
	}
}

void UGridActionSelectPath::SetOrigin(const FIntPoint& InOrigin)
{
	Origin = InOrigin;
	if (IsActive())
	{
		GenerateReachableTiles();
	}
}

void UGridActionSelectPath::InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext)
{
	Super::InternalSelect(InOwner, InGrid, InContext);
	
	if (InContext.OriginTile != FIntPoint::NoneValue)
	{
		Origin = InContext.OriginTile;
	}
	
	if (InContext.MaxPathCost >= 0)
	{
		MaxPathLength = InContext.MaxPathCost;
	}
	
	GenerateReachableTiles();
}

void UGridActionSelectPath::InternalDeselect()
{
	ClearPathDisplay();
	ClearReachableDisplay();
	if (AGridPathfinding* Pathfinding = GetPathfinding())
	{
		Pathfinding->ClearGeneratedData();
	}
	Origin = FIntPoint::NoneValue;
	Super::InternalDeselect();
}

void UGridActionSelectPath::InternalHoveredTileChanged(const FIntPoint& InHoveredTile)
{
	Super::InternalHoveredTileChanged(InHoveredTile);
	ShowPathTo(InHoveredTile);
}

void UGridActionSelectPath::InternalExecute(const FIntPoint& Index)
{
	if (!IsActive() || DisplayedPath.IsEmpty() || DisplayedPath.Last() != Index)
	{
		return;
	}
	
	SetSelectedPath(DisplayedPath);
	Super::InternalExecute(Index);
	Finish();
}

bool UGridActionSelectPath::IsTileSelectable_Implementation(const FIntPoint& Tile) const
{
	return Tile != Origin && ReachableTiles.Contains(Tile);
}

AGridPathfinding* UGridActionSelectPath::GetPathfinding() const
{
	return Grid ? Grid->GetGridPathfinding() : nullptr;
}

void UGridActionSelectPath::GenerateReachableTiles()
{
	ClearPathDisplay();
	ClearReachableDisplay();
	
	AGridPathfinding* Pathfinding = GetPathfinding();
	if (!Pathfinding || !ensure(Grid))
	{
		return;
	}
	
	TArray<FIntPoint> Tiles;
	const int32 MaxCost = MaxPathLength >= 0 ? MaxPathLength : (Context ? Context->MaxPathCost : -1);
	Pathfinding->FindPath(Tiles, Origin, Origin, true, MaxCost);
	ReachableTiles = TSet(Tiles);
	for (const FIntPoint& Tile : ReachableTiles)
	{
		Grid->AddStateToTile(Tile, ETileState::Reachable);
	}
}

void UGridActionSelectPath::ShowPathTo(const FIntPoint& Target)
{
	ClearPathDisplay();

	AGridPathfinding* Pathfinding = GetPathfinding();
	if (!Grid || !Pathfinding || !IsTileSelectable(Target))
	{
		return;
	}

	const int32 MaxCost = MaxPathLength >= 0 ? MaxPathLength : (Context ? Context->MaxPathCost : -1);
	Pathfinding->FindPath(DisplayedPath, Origin, Target, false, MaxCost);
	for (const FIntPoint& Tile : DisplayedPath)
	{
		Grid->AddStateToTile(Tile, ETileState::IsInPath);
	}
}

void UGridActionSelectPath::ClearPathDisplay()
{
	if (Grid)
	{
		for (const FIntPoint& Tile : DisplayedPath)
		{
			Grid->RemoveStateFromTile(Tile, ETileState::IsInPath);
		}
	}
	DisplayedPath.Reset();
}

void UGridActionSelectPath::ClearReachableDisplay()
{
	if (Grid)
	{
		for (const FIntPoint& Tile : ReachableTiles)
		{
			Grid->RemoveStateFromTile(Tile, ETileState::Reachable);
		}
	}
	ReachableTiles.Reset();
}
