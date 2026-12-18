// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DebugTextOnTiles.generated.h"

class AGridInstance;
class ATextRenderActor;

/**
 * Debug actor displaying the index (X, Y) of every walkable tile of a grid.
 * Meant to be a child actor of AGridVisual: it finds its AGridInstance through the parent chain
 * and stays in sync with it by listening to its delegates.
 */
UCLASS(DisplayName = "Debug Text on Tiles.", meta=(ToolTip="Debug actor displaying the index (X, Y) of every walkable tile of a grid."))
class GRIDSYSTEM_API ADebugTextOnTiles : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ADebugTextOnTiles();
	
    /**
     * Returns the text actor of the given tile. Spawns it if it doesn't exist yet.
     * @param Index Index of the tile.
     * @return The text actor of the tile, or null if the spawn failed.
     */
    UFUNCTION(BlueprintCallable, Category="Grid | DebugText")
    ATextRenderActor* GetTextActor(const FIntPoint& Index);

	UFUNCTION(BlueprintPure, Category="Grid | DebugText")
	bool WantToDisplayAnyText() const;
	
    /**
     * Refreshes the text of the given tile (content and transform).
     * Destroys the text if the tile no longer exists or isn't walkable.
     * @param Index Index of the tile.
     */
    UFUNCTION(BlueprintCallable, Category="Grid | DebugText")
    void UpdateTextOnTile(const FIntPoint& Index);

	UFUNCTION(BlueprintCallable, Category="Grid | DebugText")
	void UpdateTextOnAllTiles();
	
    /**
     * Destroys the text actor of the given tile.
     * @param Index Index of the tile.
     * @return True if a text actor was destroyed, false if there was none for this index.
     */
    UFUNCTION(BlueprintCallable, Category="Grid|DebugText")
    bool DestroyTextActor(const FIntPoint& Index);

    /** Destroys every spawned text actor. Also bound to the grid's OnGridDestroyed event. */
    UFUNCTION(BlueprintCallable, Category="Grid|DebugText")
    void ClearAllTextActors();
	
	UFUNCTION(BlueprintPure, Category="Grid | DebugText")
	bool IsShowTileIndexes() const
	{
		return bShowTileIndexes;
	}

	UFUNCTION(BlueprintPure, Category="Grid | DebugText")
	bool IsShowCostToEnterTile() const
	{
		return bShowCostToEnterTile;
	}

	UFUNCTION(BlueprintPure, Category="Grid | DebugText")
	bool IsShowCostFromStart() const
	{
		return bShowCostFromStart;
	}
	
	UFUNCTION(BlueprintPure, Category="Grid | DebugText")
	bool IsShowMinimalCostToTarget() const
	{
		return bShowMinimalCostToTarget;
	}

	UFUNCTION(BlueprintPure, Category="Grid | DebugText")
	bool IsShowSortOrder() const
	{
		return bShowSortOrder;
	}

	/**
	 * Chooses which debug texts are displayed on every tile of the grid.
	 * Texts are (re)created for every tile, so avoid calling this each frame on large grids.
	 *
	 * @param bInShowTileIndexes Show the index of each tile.
	 * @param bInShowCostToEnterTile Show the cost of entering each tile.
	 * @param bInShowCostFromStart Show the accumulated cost from the start tile.
	 * @param bInShowMinimalCostToTarget Show the estimated minimal cost to the target tile.
	 * @param bInShowSortOrder Show the sort order of each tile.
	 */
    UFUNCTION(BlueprintCallable, Category="Grid|DebugText")
    void SetShowTileTexts(const bool bInShowTileIndexes, 
    	const bool bInShowCostToEnterTile,
    	const bool bInShowCostFromStart,
    	const bool bInShowMinimalCostToTarget,
    	const bool bInShowSortOrder);
	
	
	
protected:
    virtual void BeginPlay() override;

	void BindPathfinding();
	
    /** Text actor spawned for each tile, by tile index. */
    UPROPERTY(VisibleAnywhere, Transient, Category="Grid|DebugText")
    TMap<FIntPoint, TObjectPtr<ATextRenderActor>> SpawnedTexts;

    /** Whether the tile indexes are currently displayed. */
    UPROPERTY(BlueprintReadOnly, Category="Grid | DebugText")
    bool bShowTileIndexes = false;
	
	/** Whether the cost to enter the tile is currently displayed. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | DebugText")
	bool bShowCostToEnterTile = false;
	
	/** Whether the cost from start of the tile is currently displayed. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | DebugText")
	bool bShowCostFromStart = false;
	
	/** Whether the minimal cost to the target is currently displayed. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | DebugText")
	bool bShowMinimalCostToTarget = false;
	
	UPROPERTY(BlueprintReadOnly, Category="Grid | DebugText")
	bool bShowSortOrder = false;
	
    /** Grid this actor displays the indexes for. Resolved from the parent actors in BeginPlay. */
    UPROPERTY(Transient, BlueprintReadOnly, Category="Grid|DebugText")
    TObjectPtr<AGridInstance> Grid;

};
