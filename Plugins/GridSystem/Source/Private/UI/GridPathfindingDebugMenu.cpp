// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GridPathfindingDebugMenu.h"

#include "Components/CheckBox.h"
#include "UI/Others/DebugTextOnTiles.h"

void UGridPathfindingDebugMenu::SetDefaultValues() const
{
	if (!ensureMsgf(GridPathfindingDebugMenu_DebugTextOnTiles, TEXT("UGridPathfindingDebugMenu::SetDefaultValues(): Debug Text on Tile is invalid.")))
	{
		return;
	}
	
	if (GridPathfindingDebugMenu_ShowIndexesOnTiles_CheckBox)
	{
		GridPathfindingDebugMenu_ShowIndexesOnTiles_CheckBox->SetIsChecked(GridPathfindingDebugMenu_DebugTextOnTiles->IsShowTileIndexes());
	}
	
	if (GridPathfindingDebugMenu_ShowCostToEnterTile_CheckBox)
	{
		GridPathfindingDebugMenu_ShowCostToEnterTile_CheckBox->SetIsChecked(GridPathfindingDebugMenu_DebugTextOnTiles->IsShowCostToEnterTile());
	}
	
	if (GridPathfindingDebugMenu_ShowCostFromStart_CheckBox)
	{
		GridPathfindingDebugMenu_ShowCostFromStart_CheckBox->SetIsChecked(GridPathfindingDebugMenu_DebugTextOnTiles->IsShowCostFromStart());
	}
	
	if (GridPathfindingDebugMenu_ShowMinimalCostToTarget_CheckBox)
	{
		GridPathfindingDebugMenu_ShowMinimalCostToTarget_CheckBox->SetIsChecked(GridPathfindingDebugMenu_DebugTextOnTiles->IsShowMinimalCostToTarget());
	}
	
	if (GridPathfindingDebugMenu_ShowSortOrder_CheckBox)
	{
		GridPathfindingDebugMenu_ShowSortOrder_CheckBox->SetIsChecked(GridPathfindingDebugMenu_DebugTextOnTiles->IsShowSortOrder());
	}
	
	GridPathfindingDebugMenu_DebugTextOnTiles->SetShowTileTexts(
		GridPathfindingDebugMenu_ShowIndexesOnTiles_CheckBox->IsChecked(),
		GridPathfindingDebugMenu_ShowCostToEnterTile_CheckBox->IsChecked(),
		GridPathfindingDebugMenu_ShowCostFromStart_CheckBox->IsChecked(),
		GridPathfindingDebugMenu_ShowMinimalCostToTarget_CheckBox->IsChecked(),
		GridPathfindingDebugMenu_ShowSortOrder_CheckBox->IsChecked());
}
