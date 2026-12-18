// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridMeshInstance.generated.h"

class UInstancedStaticMeshComponent;


UENUM(BlueprintType, meta=(DisplayName="Tile State", ToolTip="Interaction state of a grid tile, used to drive its visual feedback."))
enum class ETileState : uint8
{
	None UMETA(ToolTip="Default state: the tile is neither hovered nor selected."),
	Hovered UMETA(ToolTip="The cursor (mouse or gamepad focus) is currently over the tile."),
	Selected UMETA(ToolTip="The tile has been picked by the player."),
	IsNeighbour UMETA(ToolTip="Tile highlighted as a neighbour of another tile (for example the tiles reachable around the selected tile). Drives the neighbour color of the tile visual."),
	IsInPath UMETA(ToolTip="Tile that belongs to the path computed by the pathfinding (see AGridPathfinding::FindPath). Drives the path color of the tile visual."),
	IsInSpellRangeAoe UMETA(ToolTip=""),
	IsInSpellRange UMETA(ToolTip="Tile that is within the range of the currently selected spell (see FSpellRangeData_Cast::IsInRange). Drives the spell range color of the tile visual."),
	EnemyTelegraph UMETA(ToolTip="Tile targeted by an enemy's next attack."),
	Reachable UMETA(ToolTip="Tile that belogns to the tiles reachable around the selected tile.")
};

USTRUCT(BlueprintType)
struct FTileStateVisual
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	ETileState State = ETileState::None;

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FLinearColor Color = FLinearColor::White;
};

/**
 * Wrapper around an Instanced Static Mesh Component that renders grid tiles.
 * Every tile is an instance of the same mesh, and each instance is tracked by the grid cell it sits on.
 */
UCLASS(DisplayName = "Grid Mesh Instance", Category = "Grid | Mesh Instance", meta=(ToolTip="Wrapper around an Instanced Static Mesh Component that renders grid tiles. Every tile is an instance of the same mesh, and each instance is tracked by the grid cell it sits on."))
class GRIDSYSTEM_API AGridMeshInstance : public AActor
{
	GENERATED_BODY()

public:
	AGridMeshInstance();
	
	UFUNCTION(BlueprintPure, Category="Grid | Mesh Instance")
	void GetColorFromStates(const TArray<ETileState>& TileStates, FLinearColor& OutColor); 
	
	/**
	 * Sets up the mesh, material, tint color and collision of the instanced component.
	 * Call once before adding instances.
	 * @param Mesh Static mesh used by every instance.
	 * @param Material Material applied to the mesh.
	 * @param Color Color applied to the material.
	 * @param CollisionType Collision mode of the component (e.g. QueryOnly, NoCollision).
	*/
	UFUNCTION(BlueprintCallable, Category="Grid | Mesh Instance")
	void InitializeGridMeshInstance(UStaticMesh* Mesh, 
		UMaterialInterface* Material, 
		const FLinearColor& Color = FLinearColor::Black, 
		const ECollisionEnabled::Type CollisionType = ECollisionEnabled::QueryOnly) const;
	
	/**
	 * Adds an instance for the given grid tile.
	 * @param Index Grid cell the instance represents.
	 * @param Transform Transform of the new instance.
	 * @param TileStates Default state of the new instance.
	*/
	UFUNCTION(BlueprintCallable, Category="Grid | Mesh Instance")
	void AddInstance(const FIntPoint& Index, const FTransform& Transform, const TArray<ETileState>& TileStates);
	
	/**
	* Rebuild each instances of the grid mesh instance.
	* @param Indexes List of all the indexes of the grid tile map
	* @param Transforms List of all the transforms of the tile in the grid.
	*/
	UFUNCTION(BlueprintCallable, Category="Grid | Mesh Instance")
	void RebuildInstances(const TArray<FIntPoint>& Indexes, const TArray<FTransform>& Transforms);
	
	/**
	 * Removes the instance at the given grid cell. Does nothing if the cell has no instance.
	 * @param Index Grid cell whose instance is removed.
	*/
	UFUNCTION(BlueprintCallable, Category="Grid | Mesh Instance")
	void RemoveInstance(const FIntPoint& Index);
	
	/** Removes every instance and resets the cell mapping. */
	UFUNCTION(BlueprintCallable, Category="Grid | Mesh Instance")
	void ClearInstances();

protected:
	/** Component that renders every tile as an instance of the same mesh. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | Mesh Instance",
		meta=(ToolTip="Component that renders every tile as an instance of the same mesh."))
	TObjectPtr<UInstancedStaticMeshComponent> InstancedStaticMeshComponent;
	
	UPROPERTY(EditAnywhere, Config, Category="Grid | Tile State Visual")
	TArray<FTileStateVisual> StateVisuals;

	UPROPERTY(EditAnywhere, Config, Category="Grid | Tile State Visual")
	FLinearColor DefaultColor = FLinearColor::Black;
	
private:
	/** Grid cell of each instance, indexed by instance index: InstanceIndexes[i] is the cell of instance i. */
	UPROPERTY(Transient)
	TArray<FIntPoint> InstanceIndexes;
};
