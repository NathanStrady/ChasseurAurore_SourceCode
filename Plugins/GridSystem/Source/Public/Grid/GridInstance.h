

#pragma once

#include "CoreMinimal.h"
#include "GridPathfinding.h"
#include "GridShapeDefinition.h"
#include "GameFramework/Actor.h"
#include "GridInstance.generated.h"

class AGridPathfinding;
enum class ETileState : uint8;
class UGridShapeDefinition;

/** The kind of tile a grid cell is, which determines how units can interact with it. */
UENUM(BlueprintType, DisplayName="Tile Type")
enum ETileType : uint8
{
	None  UMETA(DisplayName = "None", ToolTip = "Unset / invalid tile."),
	Normal UMETA(DisplayName = "Normal", ToolTip = "Regular tile that units can stand on and move through."),
	Obstacle UMETA(DisplayName = "Obstacle", ToolTip = "Blocked tile that units cannot stand on or move through."),
};

/**
 * Runtime data for a single grid cell: its position in the grid, its type,
 * its world transform and the interaction states currently applied to it.
 */
USTRUCT(BlueprintType, DisplayName="Tile Data", meta=(ToolTip="Runtime data for a single grid cell: its position in the grid, its type, its world transform and the interaction states currently applied to it."))
struct FTileData
{
	GENERATED_USTRUCT_BODY()

	// Only the grid owner, its visual layer and the debug menu can access everything in the tile data.
	friend class AGridVisual;
	friend class AGridInstance;
	friend class AGridPathfinding;
	friend class UGridDebugMenu;

public:
	/** Default tile: index (0,0), Normal type, identity transform. */
	FTileData()
	   : Index(FIntPoint::ZeroValue)
	   , TileType(ETileType::Normal)
	   , Transform(FTransform::Identity)
	{
	}

	/** Builds a tile at the given grid index with a type and a world transform. */
	FTileData(const FIntPoint& InIndex, const ETileType InTileType, const FTransform& InTransform)
	   : Index(InIndex)
	   , TileType(InTileType)
	   , Transform(InTransform)
	{
	}

	/** @return true if units can stand on and move through this tile, based on its type. */
	bool IsTileTypeWalkable() const
	{
		return TileType != Obstacle && TileType != None;
	};
	
	bool IsOccupied() const { return IsValid(ActorOnTile); }
	bool IsFree() const { return IsTileTypeWalkable() && !IsOccupied(); }
	
	FTransform GetTileTransform() const { return Transform; }
	TArray<ETileState> GetTileStates() const { return TileStates; }
	FIntPoint GetIndex() const { return Index; }
	AActor* GetActorOnTile() const { return ActorOnTile; }
	void SetActorOnTile(AActor* InActor) { ActorOnTile = InActor; }
	

protected:
	/** Grid coordinates of the tile (column, row). */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Grid | Tile Data")
	FIntPoint Index;

	/** Kind of tile (Normal, Obstacle...), which determines walkability. */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Grid | Tile Data")
	TEnumAsByte<ETileType> TileType;

	/** World-space transform of the tile (its center and orientation). */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Grid | Tile Data")
	FTransform Transform;

	/** Interaction states currently applied to the tile (hovered, selected...). Empty means default. */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Grid | Tile Data")
	TArray<ETileState> TileStates;
	
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category="Grid | Tile Data")
	TObjectPtr<AActor> ActorOnTile = nullptr;
};





/**
 * Representation of a grid made of instanced tiles.
 * The grid center is snapped on the tile size so tile borders stay aligned with the world grid.
 */
UCLASS(DisplayName="Grid Instance", meta=(ToolTip="Representation of a grid made of instanced tiles."))
class GRIDSYSTEM_API AGridInstance : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGridInstance();
	
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	
	// Rebuilds the grid each time the actor is moved or a property changes in the editor
	virtual void OnConstruction(const FTransform& Transform) override;
	
	/**
	 * Builds the grid: clears the existing tiles, then spawns one instance per tile.
	 * @param CenterLocation World location of the grid center (snapped on the tile size).
	 * @param TileSize Size of one tile in world units.
	 * @param TileCount Number of tiles on X and Y (rounded to integers).
	 * @param Shape Shape definition providing the mesh, the material and the mesh size.
	* @param bUseEnvironment If true, each tile is placed on the ground found by a trace
	*        and tiles with no ground below are skipped.
	*        If false, all tiles are placed on a flat plane at the center height. (By default, is false)
	 * @return True if the grid was built, false if the instanced mesh component is invalid.
	*/
	UFUNCTION(BlueprintCallable, Category="Grid", meta=(ToolTip="Builds the grid: clears the existing tiles then spawns one instance per tile."))
	bool SpawnGrid(const FVector& CenterLocation, 
		const FVector& TileSize, 
		const FIntPoint& TileCount, 
		const UGridShapeDefinition* Shape,
		const bool bUseEnvironment = false);
	
	UFUNCTION(BlueprintCallable, Category="Grid", meta=(ToolTip="Rebuild the grid: clears the existing tiles and respawn the grid with the same data."))
	bool RebuildGrid();
	
	/** Removes every tile instance of the grid. */
	UFUNCTION(BlueprintCallable, Category="Grid", meta=(ToolTip="Removes every tile instance of the grid."))
	void DestroyGrid();
	
	/** Adds a tile to the grid and creates its instance. Does nothing if a tile already exists at this index. */
	UFUNCTION(BlueprintCallable, Category="Grid", meta=(DisplayName="Add Tile"))
	void AddTile(const FTileData& Data);

	/** Removes the tile matching the given data and destroys its instance. */
	UFUNCTION(BlueprintCallable, Category="Grid", meta=(DisplayName="Remove Tile"))
	void RemoveTile(const FTileData& Data);

	/** Adds a state (hovered, selected...) to the tile at the given index. */
	UFUNCTION(BlueprintCallable, Category="Grid | Tile State", meta=(DisplayName="Add State To Tile"))
	void AddStateToTile(const FIntPoint& Index, const ETileState State);
	
	/** Removes a state from the tile at the given index. */
	UFUNCTION(BlueprintCallable, Category="Grid | Tile State", meta=(DisplayName="Remove State From Tile"))
	void RemoveStateFromTile(const FIntPoint& Index, const ETileState State);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Tile State", DisplayName="Add State To Tiles")
	void AddStateToTiles(const TArray<FIntPoint>& Indexes, const ETileState State);

	UFUNCTION(BlueprintCallable, Category="Grid | Tile State", DisplayName="Remove State From Tiles")
	void RemoveStateFromTiles(const TArray<FIntPoint>& Indexes, const ETileState State);
	
	UFUNCTION(BlueprintPure, Category="Grid | Tile State", DisplayName="Get All Tiles with State")
	TArray<FIntPoint> GetAllTilesWithState(const ETileState State) const;
	
	UFUNCTION(BlueprintCallable, Category="Grid | Tile State", DisplayName="Clear State From Tiles")
	void ClearStateFromTiles(const ETileState State);
	
	/** Returns the shape definition used by this grid. */
	UFUNCTION(BlueprintPure, Category="Grid", meta=(ToolTip="Returns the shape definition used by this grid."))
	const UGridShapeDefinition* GetShapeDefinition() const { return ShapeDefinition.Get(); }

	/** Returns the world-space center of the grid. */
	UFUNCTION(BlueprintPure, Category="Grid", meta=(ToolTip="Returns the world-space center of the grid."))
	const FVector& GetGridCenterLocation() const { return GridCenterLocation; }

	/** Returns the size of a single tile. */
	UFUNCTION(BlueprintPure, Category="Grid", meta=(ToolTip="Returns the size of a single tile."))
	const FVector& GetGridTileSize() const { return GridTileSize; }

	/** Returns the number of tiles along each axis (X, Y). */
	UFUNCTION(BlueprintPure, Category="Grid", meta=(ToolTip="Returns the number of tiles along each axis (X, Y)."))
	const FIntPoint& GetGridTileCount() const { return GridTileCount; }
	
	/** Returns the world-space location of the grid's bottom-left corner. */
	UFUNCTION(BlueprintPure, Category="Grid", meta=(ToolTip="Returns the world-space location of the grid's bottom-left corner."))
	const FVector& GetGridBottomLeftCorner() const { return GridBottomLeftCorner; }
	
	/**  */
	UFUNCTION(BlueprintPure, Category="Grid", meta=(ToolTip=""))
	bool IsUsingEnvironment() const { return bShouldUseEnvironmentToGenerateTheGrid; }
	
	/**
	 * Gets the world-space location of the mouse cursor projected onto the grid.
	 * First tries a trace on the grid trace channel, then falls back to an
	 * intersection with the horizontal plane at the grid's center height.
	 *
	 * @param PlayerIndex Index of the player controller whose cursor is used.
	 * @param OutLocation World-space location under the cursor. Only valid if the function returns true.
	 * @return True if a valid location was found, false otherwise (no controller, cursor outside the viewport, ray not hitting the plane).
	 */
	UFUNCTION(BlueprintPure, Category="Grid | Controller", DisplayName="Get Cursor Location on Grid",
		meta=(ToolTip="Gets the world-space location of the mouse cursor projected onto the grid. Returns false if no valid location was found."))
	bool GetCursorLocationOnGrid(const int32 PlayerIndex, FVector& OutLocation) const;
	
	/**
	 * Converts a world-space location into the index of the grid tile that contains it.
	 * The index is relative to the grid's bottom-left corner, so (0, 0) is the bottom-left tile.
	 * No bounds check is done: a location outside the grid returns an out-of-range (possibly negative) index.
	 *
	 * @param Location World-space location to convert.
	 * @return Index (X, Y) of the tile containing Location.
	*/
	UFUNCTION(BlueprintPure, DisplayName="Get Tile Index from World Pos", Category="Grid | Controller",
		meta=(ToolTip="Converts a world-space location into the index of the grid tile that contains it. No bounds check: locations outside the grid return an out-of-range index."))
	FIntPoint GetTileIndexFromWorldPosition(const FVector& Location) const;
	
	/**
	 * Gets the world location of a tile.
	 * @param Index Index of the tile.
	 * @param OutLocation World location of the tile, only valid when the function returns true.
	 * @return True if the tile exists in the tile map, false otherwise.
	 */
	UFUNCTION(BlueprintPure, Category="Grid | Tiles")
	bool GetTileWorldLocationFromIndexPosition(const FIntPoint& Index, FVector& OutLocation) const;
	
	/**
	 * Gets the index of the grid tile under the mouse cursor.
	 * The index is relative to the grid's bottom-left corner, so (0, 0) is the bottom-left tile.
	 * No bounds check is done: a cursor outside the grid returns an out-of-range (possibly negative) index.
	 *
	 * @param PlayerIndex 
	 * @return Index (X, Y) of the tile under the cursor.
	*/
	UFUNCTION(BlueprintPure, DisplayName="Get Tile Index Under Cursor", Category="Grid | Controller",
		meta=(ToolTip="Returns the tile index under the mouse cursor."))
	FIntPoint GetTileIndexUnderCursor(const int32 PlayerIndex) const;
	
	/**
	 * Returns the configured height offset of the grid tiles above the ground.
	 * This value is available independently of the Grid Visual initialization.
	 */
	UFUNCTION(BlueprintPure, Category="Grid | Settings",
		DisplayName="Get Offset from Ground",
		meta=(ToolTip="Returns the configured height offset of grid tiles above the ground."))
	float GetOffsetFromGround() const { return OffsetFromGround; }

	/** Returns the grid tile map. */
	UFUNCTION(BlueprintPure, DisplayName="Get Grid Tile Map", Category="Grid",
		meta=(ToolTip="Returns the grid tile map."))
	const TMap<FIntPoint, FTileData>& GetGridTileMap() const { return TileMap; }
	
	/** Returns the grid pathfinding map. */
	UFUNCTION(BlueprintPure, DisplayName="Get Grid Pathfinding", Category="Grid",
		meta=(ToolTip="Returns the grid pathfinding map."))
	AGridPathfinding* GetGridPathfinding() const { return GridPathfinding; }
	
	/**
	 * Sets the configured height offset of the grid tiles above the ground.
	 * The value will be applied to the Grid Visual when it is initialized.
	 * 
	 * @param Offset New configured offset, in world units.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Settings",
		DisplayName="Set Offset from Ground",
		meta=(ToolTip="Sets the configured height offset of grid tiles above the ground."))
	void SetOffsetFromGround(float Offset);
	
	/**
	 * Sets the actor occupying a tile, or clears it when Actor is null.
	 * Does nothing if the tile does not exist in the tile map.
	 * 
	 * @param Index Index of the tile to update.
	 * @param Actor Actor now occupying the tile, or nullptr to clear it.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Tiles",
		DisplayName="Set Actor on Tile",
		meta=(ToolTip="Sets the actor occupying a tile, or clears it when the actor is null."))
	void SetActorOnTile(const FIntPoint& Index, AActor* Actor);
	
	/**
	 * Checks whether a tile can be walked on.
	 * @param Index Index of the tile to test.
	 * @return True if the tile exists in the tile map and its type is walkable, false otherwise.
	 */
	UFUNCTION(BlueprintPure, Category="Grid")
	bool IsTileWalkable(const FIntPoint& Index) const;
	
	UFUNCTION(BlueprintPure, Category="Grid")
	bool IsTileFree(const FIntPoint& Index) const;
	
	/**
	 * Checks whether an index lies within the grid bounds (0 <= X < TileCount.X, 0 <= Y < TileCount.Y).
	 * Only tests the bounds: it does not check that a tile actually exists in the tile map.
	 * @param Index Index to test.
	 * @return True if the index is inside the grid bounds, false otherwise.
	 */
	UFUNCTION(BlueprintPure, Category="Grid")
	bool IsIndexInGrid(const FIntPoint& Index) const;
	
	/** Returns the visual of the grid. */
	UFUNCTION(BlueprintPure, Category="Grid", meta=(ToolTip="Returns the visual of the grid."))
	const AGridVisual* GetGridVisual() const { return GridVisual.Get(); }
	
		
#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
	virtual void PostEditMove(bool bFinished) override;
	void PreviewGridInEditor();
#endif
	
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnTileDataUpdatedSignature, const FIntPoint&, Index);
	/** Broadcast when the data of a tile changes (state added or removed, tile added...). */
	UPROPERTY(BlueprintAssignable, Category="Grid | Events")
	FOnTileDataUpdatedSignature OnTileDataUpdated;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGridGeneratedSignature); 
	/** Broadcast when the grid is generated. */
	UPROPERTY(BlueprintAssignable, Category="Grid | Events")
	FOnGridGeneratedSignature OnGridGenerated;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGridDestroyedSignature);
	/** Broadcast after every tile instance of the grid has been removed. */
	UPROPERTY(BlueprintAssignable, Category="Grid | Events")
	FOnGridDestroyedSignature OnGridDestroyed;

protected:
	/** Child Actor that contains the grid visual layer of the grid instance. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="Grid",
			meta=(ToolTip="Child Actor that contains the grid visual layer of the grid instance."))
	TObjectPtr<UChildActorComponent> ChildActor_GridVisual;
	
	/** Child Actor that contains the grid pathfinding layer of the grid instance. */
	UPROPERTY(BlueprintReadOnly, VisibleInstanceOnly, Category="Grid",
		meta=(ToolTip="Child Actor that contains the grid pathfinding layer of the grid instance."))
	TObjectPtr<UChildActorComponent> ChildActor_GridPathfinding;

	UPROPERTY(BlueprintReadOnly, Transient, Category="Grid")
	TObjectPtr<AGridVisual> GridVisual;
	
	UPROPERTY(BlueprintReadOnly, Transient, Category="Grid")
	TObjectPtr<AGridPathfinding> GridPathfinding;
	
	/** Defines the mesh, the material and the mesh size used for each tile. The grid is not built without it. */
	UPROPERTY(EditDefaultsOnly, Category="Grid",
		meta=(ToolTip="Defines the mesh, the material and the mesh size used for each tile. The grid is not built without it."))
	TObjectPtr<const UGridShapeDefinition> ShapeDefinition;

	/** World location of the grid center. Set from the actor location and snapped on the tile size when the grid is built. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Grid",
		meta=(ToolTip="World location of the grid center. Set from the actor location and snapped on the tile size when the grid is built."))
	FVector GridCenterLocation;

	/** Size of one tile in world units. Also used as the snapping step. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Grid",
		meta=(ToolTip="Size of one tile in world units. Also used as the snapping step.", ClampMin="0.0"))
	FVector GridTileSize;

	/** Number of tiles on X and Y. Values are rounded to integers when the grid is built. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Grid",
		meta=(ToolTip="Number of tiles on X and Y. Values are rounded to integers when the grid is built.", ClampMin="1.0"))
	FIntPoint GridTileCount;
	
	/** Height above the ground at which tiles are placed, to avoid z-fighting. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Grid",
		meta=(ToolTip="Height above the ground at which tiles are placed, to avoid z-fighting."))
	float OffsetFromGround = 1.f;
	
	/** Should use the environment to generate the grid. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Grid",
		meta=(ToolTip="Should use the environment to generate the grid."))
	bool bShouldUseEnvironmentToGenerateTheGrid = false;
	
	UPROPERTY(VisibleInstanceOnly, Transient, BlueprintReadOnly, Category="Grid", meta=(ToolTip="Data representation of each tile in the grid."))
	TMap<FIntPoint, FTileData> TileMap;
	
	/** If true, the grid is generated in the editor viewport (debounced after each reconstruction). Disable it for very large grids. */
	UPROPERTY(EditAnywhere, Category="Grid|Debug", meta=(DisplayName="Preview In Editor", ToolTip="If true, the grid is generated in the editor viewport (debounced after each reconstruction). Disable it for very large grids."))
	bool bPreviewInEditor = true;
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	/** Location of the bottom left corner of the grid, used as the starting point for the tile placement. */
	UPROPERTY(Transient)
	FVector GridBottomLeftCorner;
	
	UPROPERTY(Transient)
	FQuat GridRotation = FQuat::Identity;
	
	/**
	 * Computes the snapped grid center and the bottom left corner location.
	 * @param Center [out] Snapped center of the grid.
	 * @param BottomLeft [out] Bottom left corner of the grid.
	*/
	void CalculateCenterAndGridBottomLeftCorner(FVector& Center, FVector& BottomLeft) const;

	/**
	 * Traces vertically around a location to find the ground below it.
	 * The sweep goes from +TraceHalfHeight to -TraceHalfHeight around Location (see UGridSettings).
	 * @param Location World location to trace around (only X and Y matter for the result).
	 * @param OutLocation Same X and Y as Location, with Z set to the ground height plus GroundOffset.
	 *        Left unchanged if nothing was hit.
	 * @return Returns the tile type found.
	 */
	ETileType TraceForGround(const FVector& Location, FVector& OutLocation) const;
	
	void InternalGridVisualCreated(AActor* ChildActor);
	void InternalGridPathfindingCreated(AActor* ChildActor);

};
