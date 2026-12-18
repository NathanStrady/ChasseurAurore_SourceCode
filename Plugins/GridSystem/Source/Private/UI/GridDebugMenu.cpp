// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/GridDebugMenu.h"
#include "DrawDebugHelpers.h"
#include "Grid/GridInstance.h"
#include "UI/Widgets/SpinBox_WithName.h"
#include "UI/Widgets/Vector2SpinBox.h"
#include "UI/Widgets/Vector3SpinBox.h"

// TODO Nathan Strady : Refactor this function
void UGridDebugMenu::SetDefaultValues() const
{
	if (!GridDebugMenu_Grid)
	{
		return;
	}
	
	if (GridDebugMenu_Location_Vector3SpinBox)
	{
		GridDebugMenu_Location_Vector3SpinBox->SetValue(GridDebugMenu_Grid->GetGridCenterLocation());
	}
	
	if (GridDebugMenu_TileCount_Vector2SpinBox)
	{
		GridDebugMenu_TileCount_Vector2SpinBox->SetValue(FVector2D(GridDebugMenu_Grid->GetGridTileCount().X, GridDebugMenu_Grid->GetGridTileCount().Y));
	}
	
	if (GridDebugMenu_TileSize_Vector3SpinBox)
	{
		GridDebugMenu_TileSize_Vector3SpinBox->SetValue(GridDebugMenu_Grid->GetGridTileSize());
	}
	
	if (GridDebugMenu_GridOffsetFromGround_SpinBox)
	{
		GridDebugMenu_GridOffsetFromGround_SpinBox->SetValue(GridDebugMenu_Grid->GetOffsetFromGround());
	}
	
	if (GridDebugMenu_UsingEnvironment_CheckBox)
	{
		GridDebugMenu_UsingEnvironment_CheckBox->SetIsChecked(GridDebugMenu_Grid->IsUsingEnvironment());
	}
}

void UGridDebugMenu::SpawnGrid() const
{
	if (!GridDebugMenu_Grid)
	{
		return;
	}
	
	if (!GridDebugMenu_Grid->GetShapeDefinition())
	{
		GridDebugMenu_Grid->DestroyGrid();
		return;
	}
	
	GridDebugMenu_Grid->SpawnGrid(
		GridDebugMenu_Location_Vector3SpinBox->GetValue(), 
		GridDebugMenu_TileSize_Vector3SpinBox->GetValue(), 
		FIntPoint(GridDebugMenu_TileCount_Vector2SpinBox->GetValue().X, GridDebugMenu_TileCount_Vector2SpinBox->GetValue().Y), 
		GridDebugMenu_Grid->GetShapeDefinition(),
		GridDebugMenu_UsingEnvironment_CheckBox->IsChecked()
	);
}

// TODO - Nathan Strady : Refactor Draw Grid Debug Line
void UGridDebugMenu::DrawGridDebugLine() const
{
	if (!GridDebugMenu_Grid)
	{
		return;
	}

	if (GridDebugMenu_DrawGridCenter_TextBlock)
	{
		GridDebugMenu_DrawGridCenter_TextBlock->SetText(GridDebugMenu_Grid->GetGridCenterLocation().ToText());
	}

	if (GridDebugMenu_DrawGridBottomLeft_TextBlock)
	{
		GridDebugMenu_DrawGridBottomLeft_TextBlock->SetText(GridDebugMenu_Grid->GetGridBottomLeftCorner().ToText());
	}
	
	FVector CursorLocation = FVector::ZeroVector;
	FIntPoint TileIndex = FIntPoint::ZeroValue;
	const bool bCursorValid = GridDebugMenu_Grid->GetCursorLocationOnGrid(0, CursorLocation);
	if (bCursorValid)
	{
		TileIndex = GridDebugMenu_Grid->GetTileIndexFromWorldPosition(CursorLocation);
	}

	const FText InvalidText = FText::FromString(TEXT("N/A"));
	if (GridDebugMenu_DrawMouseLocation_TextBlock)
	{
		GridDebugMenu_DrawMouseLocation_TextBlock->SetText(bCursorValid ? CursorLocation.ToText() : InvalidText);
	}

	if (GridDebugMenu_DrawHoveredTile_TextBlock)
	{
		GridDebugMenu_DrawHoveredTile_TextBlock->SetText(bCursorValid ? FText::FromString(TileIndex.ToString()) : InvalidText);
	}

	if (GridDebugMenu_DrawGridCenter_CheckBox->IsChecked())
	{
		DrawDebugSphere(GetWorld(),
			GridDebugMenu_Grid->GetGridCenterLocation(),
			100.f, 3, FColor::Yellow, false, 0.1f, 0, 10.f);

		DrawDebugSphere(GetWorld(),
			GridDebugMenu_Location_Vector3SpinBox->GetValue(),
			100.f, 3, FColor::Orange, false, 0.1f, 0, 10.f);
	}

	if (GridDebugMenu_DrawGridBottomLeft_CheckBox->IsChecked())
	{
		DrawDebugSphere(GetWorld(),
			GridDebugMenu_Grid->GetGridBottomLeftCorner(),
			100.f, 3, FColor::Red, false, 0.1f, 0, 10.f);
	}

	if (GridDebugMenu_DrawGridBounds_CheckBox->IsChecked())
	{
		DrawDebugBox(GetWorld(),
			GridDebugMenu_Grid->GetGridCenterLocation(),
			GridDebugMenu_Grid->GetGridCenterLocation() - GridDebugMenu_Grid->GetGridBottomLeftCorner(),
			FColor::Orange, false, 0.1f, 0, 10.f);
	}

	if (bCursorValid && GridDebugMenu_DrawMouseLocation_CheckBox->IsChecked())
	{
		DrawDebugSphere(GetWorld(),
			CursorLocation,
			15.f, 12, FColor::Yellow, false, 0.1f, 0, 1.f);
	}

	if (bCursorValid && GridDebugMenu_DrawHoveredTile_CheckBox->IsChecked())
	{
		if (const FTileData* const TileData = GridDebugMenu_Grid->GetGridTileMap().Find(TileIndex))
		{
			DrawDebugBox(GetWorld(),
				TileData->Transform.GetLocation(),
				FVector(35.f, 35.f, 5.f),
				FColor::Red, false, 0.1f, 0, 1.f);
		}
	}
}