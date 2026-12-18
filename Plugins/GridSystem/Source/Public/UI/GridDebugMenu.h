// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "Components/CheckBox.h"
#include "GridDebugMenu.generated.h"

class UCommonTextBlock;
class AGridInstance;
class UVector3SpinBox;
class UVector2SpinBox;
class USpinBox_WithName;


UCLASS()
class GRIDSYSTEM_API UGridDebugMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	/** Sets the spin boxes to their default values. */
	UFUNCTION(BlueprintCallable, Category="Debug|Grid", meta=(ToolTip="Sets the spin boxes to their default values."))
	void SetDefaultValues() const;

	UFUNCTION(BlueprintCallable, Category="Debug|Grid")
	void SpawnGrid() const;
	
	
protected:
	UFUNCTION(BlueprintCallable, Category="Debug|Grid")
	void DrawGridDebugLine() const;
	
	UPROPERTY(BlueprintReadWrite, Category="Debug|Grid", DisplayName="Grid")
	TObjectPtr<AGridInstance> GridDebugMenu_Grid;

	UPROPERTY(BlueprintReadOnly, DisplayName="Regen Delay", meta=(BindWidget))
	TObjectPtr<USpinBox_WithName> GridDebugMenu_RegenDelay_SpinBox;
	
	UPROPERTY(BlueprintReadOnly, DisplayName="Location Spin Box", meta=(BindWidget))
	TObjectPtr<UVector3SpinBox>  GridDebugMenu_Location_Vector3SpinBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Tile Size Spin Box", meta=(BindWidget) )
	TObjectPtr<UVector3SpinBox>  GridDebugMenu_TileSize_Vector3SpinBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Tile Count Spin Box", meta=(BindWidget))
	TObjectPtr<UVector2SpinBox>  GridDebugMenu_TileCount_Vector2SpinBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Grid Offset From Ground Spin Box", meta=(BindWidget))
	TObjectPtr<USpinBox_WithName> GridDebugMenu_GridOffsetFromGround_SpinBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Using Environment Check Box", meta=(BindWidget))
	TObjectPtr<UCheckBox>  GridDebugMenu_UsingEnvironment_CheckBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Grid Bounds Check Box", meta=(BindWidget))
	TObjectPtr<UCheckBox>  GridDebugMenu_DrawGridBounds_CheckBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Grid Center Check Box", meta=(BindWidget))
	TObjectPtr<UCheckBox>  GridDebugMenu_DrawGridCenter_CheckBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Grid Center Text Block", meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> GridDebugMenu_DrawGridCenter_TextBlock;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Grid Bottom Left Check Box", meta=(BindWidget))
	TObjectPtr<UCheckBox>  GridDebugMenu_DrawGridBottomLeft_CheckBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Grid Bottom Left Text Block", meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> GridDebugMenu_DrawGridBottomLeft_TextBlock;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Mouse Location Check Box", meta=(BindWidget))
	TObjectPtr<UCheckBox>  GridDebugMenu_DrawMouseLocation_CheckBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Mouse Location Text Block", meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> GridDebugMenu_DrawMouseLocation_TextBlock;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Hovered Tile Check Box", meta=(BindWidget))
	TObjectPtr<UCheckBox>  GridDebugMenu_DrawHoveredTile_CheckBox;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug|Grid", DisplayName="Draw Hovered Tile Text Block", meta=(BindWidgetOptional))
	TObjectPtr<UCommonTextBlock> GridDebugMenu_DrawHoveredTile_TextBlock;
};
