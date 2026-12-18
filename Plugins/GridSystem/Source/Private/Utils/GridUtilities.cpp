// Fill out your copyright notice in the Description page of Project Settings.


#include "Utils/GridUtilities.h"

#include "Grid/GridInstance.h"

void UGridUtilities::SnapVectorToVector(const FVector& V1, const FVector& V2, FVector& Out)
{
	const double X_Snapping = FMath::GridSnap(V1.X, V2.X);
	const double Y_Snapping = FMath::GridSnap(V1.Y, V2.Y);
	const double Z_Snapping = FMath::GridSnap(V1.Z, V2.Z);
	Out.X = X_Snapping;
	Out.Y = Y_Snapping;
	Out.Z = Z_Snapping;
}

bool UGridUtilities::IsFloatEven(float Value)
{
	return IsEven(Value);
}

bool UGridUtilities::IsIntEven(int32 Value)
{
	return IsEven(Value);
}

bool UGridUtilities::IsTileTypeWalkable(const FTileData& Data)
{
	return Data.IsTileTypeWalkable();
}

int32 UGridUtilities::GetMinimumCostBetweenTwoTiles(const FIntPoint& Start, const FIntPoint& Target,
	const EGridMovementMode MovementMode)
{
	const int32 DX = FMath::Abs(Target.X - Start.X);
	const int32 DY = FMath::Abs(Target.Y - Start.Y);
	
	switch (MovementMode)
	{
	case EGridMovementMode::Diagonal:
		// Chebyshev: diagonal step = 1
		return FMath::Max(DX, DY);

	case EGridMovementMode::Cardinal:
	default:
		// Manhattan
		return DX + DY;
	}
}

FIntPoint UGridUtilities::GetPushDirection(const FIntPoint& Start, const FIntPoint& Target,
                                           EGridMovementMode MovementMode)
{
	const FIntPoint Delta = Target - Start;
	if (MovementMode == EGridMovementMode::Cardinal)
	{
		return FMath::Abs(Delta.X) >= FMath::Abs(Delta.Y)
			? FIntPoint(FMath::Sign(Delta.X), 0)
			: FIntPoint(0, FMath::Sign(Delta.Y));
	}
	
	return FIntPoint(FMath::Sign(Delta.X), FMath::Sign(Delta.Y));
}

bool UGridUtilities::GetWorldStepDirection(const AGridInstance* Grid, const FIntPoint& FromIndex, const FIntPoint& Step,
	FVector& OutDirection)
{
	OutDirection = FVector::ZeroVector;

	FVector FromLocation;
	if (!IsValid(Grid) || Step == FIntPoint::ZeroValue || !Grid->GetTileWorldLocationFromIndexPosition(FromIndex, FromLocation))
	{
		return false;
	}

	FVector OtherLocation;
	if (Grid->GetTileWorldLocationFromIndexPosition(FromIndex + Step, OtherLocation))
	{
		OutDirection = (OtherLocation - FromLocation).GetSafeNormal2D();
	}
	else if (Grid->GetTileWorldLocationFromIndexPosition(FromIndex - Step, OtherLocation))
	{
		OutDirection = (FromLocation - OtherLocation).GetSafeNormal2D();
	}

	return !OutDirection.IsNearlyZero();
}

int32 UGridUtilities::GetProjectionOnDirection(const FIntPoint& Index, const FIntPoint& Direction)
{
	return Index.X * Direction.X + Index.Y * Direction.Y;
}

bool UGridUtilities::GetWorldLocationFromTile(AGridInstance* Grid, const FIntPoint& Tile, const float ZOffset,
                                              FVector& OutLocation)
{
	if (!IsValid(Grid))
	{
		return false;
	}

	Grid->GetTileWorldLocationFromIndexPosition(Tile, OutLocation);
	OutLocation.Z += ZOffset;
	return true;
}


TArray<FVector> UGridUtilities::GetWorldPathFromTiles(AGridInstance* Grid, const TArray<FIntPoint>& Tiles,
                                                      const float ZOffset)
{
	TArray<FVector> WorldPath;
	if (!IsValid(Grid))
	{
		return WorldPath;
	}

	WorldPath.Reserve(Tiles.Num());
	for (const FIntPoint& Tile : Tiles)
	{
		FVector Location;
		if (GetWorldLocationFromTile(Grid, Tile, ZOffset, Location))
		{
			WorldPath.Add(Location);
		}
	}
	return WorldPath;
}



