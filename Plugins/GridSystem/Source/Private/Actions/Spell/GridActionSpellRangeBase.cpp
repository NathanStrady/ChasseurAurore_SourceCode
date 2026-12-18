// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/Spell/GridActionSpellRangeBase.h"
#include "Grid/GridInstance.h"
#include "Grid/GridMeshInstance.h"
#include "Spell/SpellPatternUtilities.h"

UGridActionSpellRangeBase::UGridActionSpellRangeBase(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	bExecuteActionOnHover = false;
}

void UGridActionSpellRangeBase::SetRangeData(const FSpellRangeData_Cast& NewRangeData)
{
	RangeData = NewRangeData;
	if (IsActive() && Context)
	{
		ShowRange(Context->OriginTile);
	}
}

void UGridActionSpellRangeBase::SetAoeData(const FSpellRangeData_Cast& NewAoeData)
{
	AoeData = NewAoeData;
	bIsAoe = AoeData.IsSet();
	if (!bIsAoe)
	{
		ClearRangeAoe(); 
	}
}

void UGridActionSpellRangeBase::InternalDeselect()
{
	ClearRange(); 
	ClearRangeAoe();
	Super::InternalDeselect();
}

void UGridActionSpellRangeBase::ShowRange(const FIntPoint& Origin)
{
	ClearRangeAoe();
	ClearRange();
	RangeTiles = USpellPatternUtilities::GetTilesInGrid(Grid, Origin, RangeData, FIntPoint::NoneValue);
	Grid->AddStateToTiles(RangeTiles, ETileState::IsInSpellRange);
}

void UGridActionSpellRangeBase::ShowRangeAoe(const FIntPoint& Origin)
{
	ClearRangeAoe();
	const FIntPoint Dir = UGridUtilities::GetDirectionToTile(Context->OriginTile, Origin);
	AoeTiles = USpellPatternUtilities::GetTilesInGrid(Grid, Origin, AoeData, Dir);
	Grid->AddStateToTiles(AoeTiles, ETileState::IsInSpellRangeAoe);
}

void UGridActionSpellRangeBase::ClearRange()
{
	RangeTiles.Reset();
	if (!Grid)
	{
		return;
	}
	Grid->ClearStateFromTiles(ETileState::IsInSpellRange);
}

void UGridActionSpellRangeBase::ClearRangeAoe()
{
	AoeTiles.Reset();
	if (!Grid)
	{
		return;
	}
	Grid->ClearStateFromTiles(ETileState::IsInSpellRangeAoe);
}
