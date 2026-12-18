// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/GridActionSelectTile.h"

UGridActionSelectTile::UGridActionSelectTile(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	bExecuteActionOnHover = false;
}

bool UGridActionSelectTile::ConfirmSelection()
{
	if (!bMultiSelect || !IsActive() || SelectedByThisAction.Num() < MinTiles)
	{
		return false;
	}

	bFinished = true;
	Finish(); 
	return true;
}

void UGridActionSelectTile::InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid,
                                           const FGridActionContext& InContext)
{
	Super::InternalSelect(InOwner, InGrid, InContext);
	SelectedByThisAction.Reset();
	bFinished = false;

	if (bMultiSelect && bClearPreviousSelection)
	{
		ClearSelectedTiles();
	}
}

void UGridActionSelectTile::InternalExecute(const FIntPoint& Index)
{
	if (!bMultiSelect)
	{
		if (!IsTileSelectable(Index))
		{
			return;
		}

		if (bClearPreviousSelection)
		{
			ClearSelectedTiles();
			SelectedByThisAction.Reset();
		}

		if (!bFinishOnSelect)
		{
			for (int32 i = SelectedByThisAction.Num() - 1; i >= 0; --i)
			{
				RemoveLastSelectedTile(SelectedByThisAction[i]);
			}
			SelectedByThisAction.Reset();
		}

		AddSelectedTile(Index);
		SelectedByThisAction.Add(Index);

		if (bFinishOnSelect)
		{
			bFinished = true;
			Super::InternalExecute(Index);
			Finish();
		}
		else
		{
			Super::InternalExecute(Index); 
		}
		return;
	}
	
	if (SelectedByThisAction.Contains(Index))
	{
		SelectedByThisAction.RemoveSingle(Index);
		RemoveLastSelectedTile(Index);
		Super::InternalExecute(Index); 
		return;
	}

	if (SelectedByThisAction.Num() >= MaxTiles || !IsTileSelectable(Index))
	{
		return;
	}

	AddSelectedTile(Index);
	SelectedByThisAction.Add(Index);
	Super::InternalExecute(Index);

	if (bAutoFinishOnMax && SelectedByThisAction.Num() >= MaxTiles)
	{
		ConfirmSelection();
	}
}

void UGridActionSelectTile::InternalDeselect()
{
	if (!bFinished)
	{
		for (int32 i = SelectedByThisAction.Num() - 1; i >= 0; --i)
		{
			RemoveLastSelectedTile(SelectedByThisAction[i]);
		}
	}

	SelectedByThisAction.Reset();
	bFinished = false;
	Super::InternalDeselect();
}

bool UGridActionSelectTile::IsTileSelectable_Implementation(const FIntPoint& Tile) const
{
	return Tile != FIntPoint::NoneValue;
}
