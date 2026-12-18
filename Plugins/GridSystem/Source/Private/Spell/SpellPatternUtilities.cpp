// Fill out your copyright notice in the Description page of Project Settings.


#include "Spell/SpellPatternUtilities.h"

#include "Grid/GridInstance.h"
#include "Spell/SpellTypes.h"

namespace
{
	// Adds the tiles at exactly Distance from Origin, along the axes and/or the diagonals.
	void AddRing(TArray<FIntPoint>& Out, const FIntPoint& Origin, const int32 Distance, const bool bAxes, const bool bDiagonals)
	{
		if (Distance == 0)
		{
			Out.Add(Origin);
			return;
		}

		if (bAxes)
		{
			Out.Add(Origin + FIntPoint(Distance, 0));
			Out.Add(Origin + FIntPoint(-Distance, 0));
			Out.Add(Origin + FIntPoint(0, Distance));
			Out.Add(Origin + FIntPoint(0, -Distance));
		}

		if (bDiagonals)
		{
			Out.Add(Origin + FIntPoint(Distance, Distance));
			Out.Add(Origin + FIntPoint(Distance, -Distance));
			Out.Add(Origin + FIntPoint(-Distance, Distance));
			Out.Add(Origin + FIntPoint(-Distance, -Distance));
		}
	}

	TArray<FIntPoint> BuildRings(const FIntPoint& Origin, const FIntPoint& RangeMinMax, const bool bAxes, const bool bDiagonals)
	{
		TArray<FIntPoint> Result;
		for (int32 D = FMath::Max(RangeMinMax.X, 0); D <= RangeMinMax.Y; ++D)
		{
			AddRing(Result, Origin, D, bAxes, bDiagonals);
		}
		return Result;
	}
}

TArray<FIntPoint> USpellPatternUtilities::GetIndexesFromPatternAndRange(const FIntPoint& OriginIndex,
                                                        ESpellRangeData_Pattern RangePattern, const FIntPoint& RangeMinMax, const FIntPoint& Direction)
{
	switch (RangePattern)
	{
		case ESpellRangeData_Pattern::Line:         
			return GetPattern_Line(OriginIndex, RangeMinMax);
		case ESpellRangeData_Pattern::Ray:
			return GetPattern_Ray(OriginIndex, RangeMinMax, Direction);
		case ESpellRangeData_Pattern::Sweep:
			return GetPattern_Sweep(OriginIndex, RangeMinMax, Direction);
		case ESpellRangeData_Pattern::Diagonal:    
			return GetPattern_Diagonal(OriginIndex, RangeMinMax);
		case ESpellRangeData_Pattern::HalfDiagonal: 
			return GetPattern_HalfDiagonal(OriginIndex, RangeMinMax);
		case ESpellRangeData_Pattern::Star:         
			return GetPattern_Star(OriginIndex, RangeMinMax);
		case ESpellRangeData_Pattern::Diamond:      
			return GetPattern_Diamond(OriginIndex, RangeMinMax);
		case ESpellRangeData_Pattern::Square:       
			return GetPattern_Square(OriginIndex, RangeMinMax);
		default:           
			ensureMsgf(false, TEXT("USpell::GetIndexesFromPatternAndRange() : Unknown Spell RangePattern %d"), RangePattern);
			return GetPattern_None(OriginIndex, RangeMinMax);
	}
	
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_None(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax)
{
	return {};
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_Line(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax)
{
	return BuildRings(OriginIndex, RangeMinMax, true, false);
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_Ray(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax,
	const FIntPoint& Direction)
{
	const FIntPoint Step(FMath::Sign(Direction.X), FMath::Sign(Direction.Y));
	if (Step == FIntPoint::ZeroValue)
	{
		return {};
	}

	TArray<FIntPoint> Result;
	for (int32 D = FMath::Max(RangeMinMax.X, 0); D <= RangeMinMax.Y; ++D)
	{
		Result.Add(OriginIndex + Step * D);
	}
	return Result;
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_Sweep(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax,
	const FIntPoint& Direction)
{
	const FIntPoint Step(FMath::Sign(Direction.X), FMath::Sign(Direction.Y));
	if (Step == FIntPoint::ZeroValue)
	{
		return {};
	}

	// Perpendicular to the facing direction (90° rotation).
	const FIntPoint Side(-Step.Y, Step.X);
	TArray<FIntPoint> Result;
	for (int32 D = FMath::Max(RangeMinMax.X, 0); D <= RangeMinMax.Y; ++D)
	{
		const FIntPoint Center = OriginIndex + Step * D;
		Result.Add(Center - Side);
		Result.Add(Center);
		Result.Add(Center + Side);
	}
	return Result;
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_Diagonal(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax)
{
	return BuildRings(OriginIndex, RangeMinMax, false, true);
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_HalfDiagonal(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax)
{
	// TODO: shape not defined yet.
	return {};
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_Star(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax)
{
	return BuildRings(OriginIndex, RangeMinMax, true, true);
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_Diamond(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax)
{
	TArray<FIntPoint> Result;
	const int32 Min = FMath::Max(RangeMinMax.X, 0);
	const int32 Max = RangeMinMax.Y;

	for (int32 X = -Max; X <= Max; ++X)
	{
		for (int32 Y = -Max; Y <= Max; ++Y)
		{
			const int32 Distance = FMath::Abs(X) + FMath::Abs(Y);
			if (Distance >= Min && Distance <= Max)
			{
				Result.Add(OriginIndex + FIntPoint(X, Y));
			}
		}
	}
	return Result;
}

TArray<FIntPoint> USpellPatternUtilities::GetPattern_Square(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax)
{
	TArray<FIntPoint> Result;
	const int32 Min = FMath::Max(RangeMinMax.X, 0);
	const int32 Max = RangeMinMax.Y;

	for (int32 X = -Max; X <= Max; ++X)
	{
		for (int32 Y = -Max; Y <= Max; ++Y)
		{
			const int32 Distance = FMath::Max(FMath::Abs(X), FMath::Abs(Y));
			if (Distance >= Min && Distance <= Max)
			{
				Result.Add(OriginIndex + FIntPoint(X, Y));
			}
		}
	}
	return Result;
}

TArray<FIntPoint> USpellPatternUtilities::GetTilesInGrid(const AGridInstance* Grid, const FIntPoint& Origin,
	const FSpellRangeData_Cast& CastData, const FIntPoint& Direction)
{
	if (!IsValid(Grid) || Origin == FIntPoint::NoneValue || !CastData.IsSet())
	{
		return {};
	}

	TArray<FIntPoint> Tiles = GetIndexesFromPatternAndRange(Origin, CastData.Pattern, CastData.RangeMinMax, Direction);
	Tiles.RemoveAll([Grid](const FIntPoint& Tile)
	{
		return !Grid->IsIndexInGrid(Tile);
	});
	return Tiles;
}


