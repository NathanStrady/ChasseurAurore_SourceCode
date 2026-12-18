// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DeveloperSettings.h"
#include "UI/Others/DebugTextOnTiles.h"
#include "GridSettings.generated.h"

class ADebugTextOnTiles;
struct FTileStateVisual;
class AGridVisual;
class AGridMeshInstance;

/** Project-wide settings of the grid system. */
UCLASS(Config = Game, DefaultConfig, meta = (DisplayName = "Grid"))
class GRIDSYSTEM_API UGridSettings : public UDeveloperSettings
{
	GENERATED_BODY()
	
public:
	UGridSettings();

	/** Mesh instance actor class that renders the tiles. Set a Blueprint child to customize it. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Grid Generation",
		meta = (ToolTip = "Mesh instance actor class that renders the tiles. Set a Blueprint child to customize it."))
	TSoftClassPtr<AGridMeshInstance> GridMeshInstanceClass;

	/** Trace channel used to find the ground under each tile. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Ground Detection",
		meta = (ToolTip = "Trace channel used to find the ground under each tile."))
	TEnumAsByte<ECollisionChannel> GroundTraceChannel = ECC_Visibility;
	
	/** Half height of the vertical trace used to find the ground. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Ground Detection",
		meta = (ClampMin = "0.0", ToolTip = "Half height of the vertical trace used to find the ground."))
	float TraceHalfHeight = 1000.f;
	
	/** Trace channel used to find the grid. */
	UPROPERTY(Config, EditDefaultsOnly, Category = "Grid Detection",
		meta = (ToolTip = "Trace channel used to find the grid."))
	TEnumAsByte<ECollisionChannel> GridTraceChannel = ECC_Visibility;

	UPROPERTY(Config, EditDefaultsOnly, Category = "Actor Detection",
	meta = (ToolTip = "Trace channel used to find the actor on the grid."))
	TEnumAsByte<ECollisionChannel> ActorTraceChannel = ECC_Visibility;
	
	UPROPERTY(Config, EditDefaultsOnly, Category = "Grid Debug")
	TSubclassOf<ADebugTextOnTiles> GridDebugText = ADebugTextOnTiles::StaticClass();
	
};
