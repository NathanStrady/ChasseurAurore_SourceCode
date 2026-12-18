// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridPathfinding.generated.h"

class AGridInstance;

USTRUCT(BlueprintType)
struct FTilePathData
{
	GENERATED_BODY()
	
	friend class AGridPathfinding;
	
public:
	FTilePathData() : Index(FIntPoint(-999, -999))
	{
		
	}
	
	FTilePathData(const FIntPoint& InIndex, const FIntPoint InPreviousIndex)
		: Index(InIndex)
		, PreviousIndex(InPreviousIndex)
	{
	}

	/** Fully specified tile, used when a better path to it is found. */
	FTilePathData(const FIntPoint& InIndex, const int32 InCostToEnterTile, const int32 InCostFromStart,
				  const int32 InMinimumCostToTarget, const FIntPoint& InPreviousIndex)
		: Index(InIndex)
		, CostToEnterTile(InCostToEnterTile)
		, CostFromStart(InCostFromStart)
		, MinimumCostToTarget(InMinimumCostToTarget)
		, PreviousIndex(InPreviousIndex)
	{
	}
	
	FIntPoint GetIndex() const { return Index; }
	int32 GetCostToEnterTile() const { return CostToEnterTile; }
	int32 GetCostFromStart() const { return CostFromStart; }
	FIntPoint GetPreviousIndex() const { return PreviousIndex; }
	int32 GetMinimumCostToTarget() const { return MinimumCostToTarget; }
	
	/** F cost: CostFromStart + MinimumCostToTarget. The open tile with the lowest F is expanded first. */
	int32 GetTotalCost() const { return CostFromStart + MinimumCostToTarget; }

	
protected:
	
	/** Grid index (X, Y) of the tile this data belongs to. */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Grid | Pathfinding Data")
	FIntPoint Index = FIntPoint::ZeroValue;

	/** Cost to enter the tile (terrain cost, e.g. 1 for normal ground, higher for rough terrain). */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Grid | Pathfinding Data")
	int32 CostToEnterTile = 1;

	/** G cost: total accumulated cost of the cheapest known path from the start tile to this tile. */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Grid | Pathfinding Data")
	int32 CostFromStart = 999999;

	/** H cost (heuristic): estimated minimum cost from this tile to the target tile, ignoring obstacles. */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Grid | Pathfinding Data")
	int32 MinimumCostToTarget = 999999;

	/** Index of the tile we came from on the best known path, used to rebuild the path once the target is reached. */
	UPROPERTY(BlueprintReadOnly, VisibleAnywhere, Category = "Grid | Pathfinding Data")
	FIntPoint PreviousIndex = FIntPoint(-999, -999);
};

struct FTilePathDataPredicate
{
	bool operator()(const FTilePathData& A, const FTilePathData& B) const
	{
		const int32 FA = A.GetTotalCost();
		const int32 FB = B.GetTotalCost();
		return FA != FB ? FA < FB : A.GetMinimumCostToTarget() < B.GetMinimumCostToTarget();
	}
};


DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPathFoundSignature, const TArray<FIntPoint>&, Path);
DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnPathfindingDataUpdatedSignature, const FIntPoint&, Index);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPathfindingDataClearedSignature);

/**
 * Computes paths on an AGridInstance using the A* algorithm (4-direction movement).
 * Call FindPath() to get the cheapest path between two tile indexes.
 */
UCLASS()
class GRIDSYSTEM_API AGridPathfinding : public AActor
{
    GENERATED_BODY()

    friend class AGridInstance;

public:
    AGridPathfinding();

    virtual void OnConstruction(const FTransform& Transform) override;

    /**
     * Returns the walkable neighbors of a tile.
     * @param Index Index of the tile whose neighbors are requested. It becomes the parent of each returned neighbor.
     * @return Walkable neighbors that exist on the grid.
     */
    UFUNCTION(BlueprintPure, Category = "Grid | Pathfinding")
    TArray<FTilePathData> GetValidTileNeighbors(const FIntPoint& Index) const;

	UFUNCTION(BlueprintPure, Category = "Grid | Pathfinding")
	const TMap<FIntPoint, FTilePathData>& GetPathfindingMap() const { return PathfindingMap; }
	
	UFUNCTION(BlueprintPure, Category = "Grid | Pathfinding")
	const TArray<FTilePathData>& GetOpenList() const { return OpenList; }
	
    /**
     * Checks that the current search input can be used.
     * @return True if the grid is valid and the start and target are different, walkable tiles.
     */
    UFUNCTION(BlueprintPure, Category = "Grid | Pathfinding")
    bool IsInputDataValid() const;

    /**
     * Finds the cheapest path between two tiles with A*.
     * @param OutPath Tile indexes from Start to Target (Start not included). Empty if no path exists.
     * @param Start Index of the first tile.
     * @param Target Index of the tile to reach.
     * @param bReturnReachable 
     * @param PathLength
     * @return True if a path was found.
     */
    UFUNCTION(BlueprintCallable, Category = "Grid | Pathfinding")
    bool FindPath(
    	TArray<FIntPoint>& OutPath,
    	const FIntPoint& Start, 
    	const FIntPoint& Target, 
    	const bool bReturnReachable = false,
    	const int32 PathLength = 1
    	);

    /** Resets the data generated by the last search (open list, closed list, pathfinding map). */
    UFUNCTION(BlueprintCallable, Category = "Grid | Pathfinding")
    void ClearGeneratedData();
	
	UPROPERTY(BlueprintAssignable)
	FOnPathFoundSignature OnPathFounded;
	
	UPROPERTY(BlueprintAssignable)
	FOnPathfindingDataUpdatedSignature OnPathfindingDataUpdated;
	
	UPROPERTY(BlueprintAssignable)
	FOnPathfindingDataClearedSignature OnPathfindingDataCleared;

protected:
	/** Grid the pathfinding runs on. */
    UPROPERTY(Transient, BlueprintReadOnly, Category = "Grid | Pathfinding",
        meta = (ToolTip = "Grid the pathfinding runs on."))
    TObjectPtr<AGridInstance> Grid;

    /** Best known data (costs and parent) of every tile discovered during the last search. Used to rebuild the path. */
    UPROPERTY(Transient, VisibleAnywhere, Category = "Grid | Pathfinding Data",
        meta = (ToolTip = "Best known data of every tile discovered during the last search."))
    TMap<FIntPoint, FTilePathData> PathfindingMap;

private:
    /**
     * Returns the 4 cardinal neighbor indexes of a tile, whether they exist on the grid or not.
     * @param Index Index of the tile whose neighbors are requested.
     */
    TArray<FIntPoint> GetNeighborIndexes(const FIntPoint& Index) const;

    /**
     * Registers a tile for the first time: stores it in PathfindingMap and pushes it in the open list.
     * @param TilePathData Data of the discovered tile (costs and parent index).
     */
    void DiscoverTile(const FTilePathData& TilePathData);

    /**
     * Pushes a tile in the open list heap, ordered by lowest total cost.
     * @param TilePathData Data of the tile to push.
     */
    void InsertTileInOpenList(const FTilePathData& TilePathData);

    /**
     * Pops the cheapest tile from the open list and discovers its neighbors.
     * @return True when the popped tile is the target, false otherwise (stale entries are skipped).
     */
    bool AnalyzeNextDiscoverTile();

    /**
     * Discovers a neighbor of the current tile, or updates it if a cheaper path to it was found.
     * @param Neighbor Neighbor of CurrentDiscoveredTile, as returned by GetValidTileNeighbors().
     */
    void DiscoverNeighbor(const FTilePathData& Neighbor);

    /**
     * Walks back from the target to the start through the parent indexes.
     * @return The path from Start to Target (both included), or an empty array if the parent chain is broken.
     */
    TArray<FIntPoint> BuildPath() const;

    /** Index of the tile the current search starts from. */
    UPROPERTY(Transient, VisibleAnywhere, Category = "Grid | Pathfinding Data",
        meta = (ToolTip = "Index of the tile the current search starts from."))
    FIntPoint StartIndex = FIntPoint::ZeroValue;

    /** Index of the tile the current search tries to reach. */
    UPROPERTY(Transient, VisibleAnywhere, Category = "Grid | Pathfinding Data",
        meta = (ToolTip = "Index of the tile the current search tries to reach."))
    FIntPoint TargetIndex = FIntPoint::ZeroValue;

    /** Tile currently being analyzed (the cheapest one taken from the open list). */
    UPROPERTY(Transient, VisibleAnywhere, Category = "Grid | Pathfinding Data",
        meta = (ToolTip = "Tile currently being analyzed (the cheapest one taken from the open list)."))
    FTilePathData CurrentDiscoveredTile;

    /** Discovered tiles waiting to be analyzed, stored as a binary heap (lowest total cost first). May contain stale duplicates. */
    UPROPERTY(Transient, VisibleAnywhere, Category = "Grid | Pathfinding Data",
        meta = (ToolTip = "Discovered tiles waiting to be analyzed (binary heap, lowest total cost first)."))
    TArray<FTilePathData> OpenList;

    /** Indexes of the tiles already analyzed. A closed tile is never analyzed again. */
    UPROPERTY(Transient, VisibleAnywhere, Category = "Grid | Pathfinding Data",
        meta = (ToolTip = "Indexes of the tiles already analyzed."))
    TSet<FIntPoint> ClosedList;
	
	int32 MaxPathLength;
	
	bool bReturnReachableTiles = false;
};
