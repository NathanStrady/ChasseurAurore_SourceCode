// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CommonActivatableWidget.h"
#include "GridPathfindingDebugMenu.generated.h"

class ADebugTextOnTiles;
class AGridInstance;
class UCheckBox;


UCLASS()
class GRIDSYSTEM_API UGridPathfindingDebugMenu : public UCommonActivatableWidget
{
	GENERATED_BODY()
	
public:
	/** Sets the spin boxes to their default values. */
	UFUNCTION(BlueprintCallable, Category="Debug|Grid", meta=(ToolTip="Sets the spin boxes to their default values."))
	void SetDefaultValues() const;
	
protected:
	UPROPERTY(BlueprintReadWrite, Category="Debug | Grid", DisplayName="Debug Text On Tiles")
	TObjectPtr<ADebugTextOnTiles> GridPathfindingDebugMenu_DebugTextOnTiles;
	
	UPROPERTY(BlueprintReadOnly, Category="Debug | Grid", DisplayName="Show Indexes On Tiles", meta=(BindWidget))
	TObjectPtr<UCheckBox> GridPathfindingDebugMenu_ShowIndexesOnTiles_CheckBox;

	UPROPERTY(BlueprintReadOnly, Category="Debug | Grid", DisplayName="Show Cost From Start", meta=(BindWidget))
	TObjectPtr<UCheckBox> GridPathfindingDebugMenu_ShowCostFromStart_CheckBox;

	UPROPERTY(BlueprintReadOnly, Category="Debug | Grid", DisplayName="Show Cost To Enter Tile", meta=(BindWidget))
	TObjectPtr<UCheckBox> GridPathfindingDebugMenu_ShowCostToEnterTile_CheckBox;

	UPROPERTY(BlueprintReadOnly, Category="Debug | Grid", DisplayName="Show Minimal Cost To Target", meta=(BindWidget))
	TObjectPtr<UCheckBox> GridPathfindingDebugMenu_ShowMinimalCostToTarget_CheckBox;

	UPROPERTY(BlueprintReadOnly, Category="Debug | Grid", DisplayName="Show Sort Order", meta=(BindWidget))
	TObjectPtr<UCheckBox> GridPathfindingDebugMenu_ShowSortOrder_CheckBox;
};
