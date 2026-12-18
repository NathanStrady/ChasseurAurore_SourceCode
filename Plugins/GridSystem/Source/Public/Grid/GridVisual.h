// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridVisual.generated.h"

struct FTileData;
class AGridMeshInstance;
class AGridInstance;

/**
 * Visual representation of a grid.
 * Owns the Grid Mesh Instance that renders the tiles and keeps it in sync with the data of the owning Grid Instance.
 */
UCLASS(DisplayName="Grid Visual", meta=(ToolTip="Visual representation of a grid. Owns the Grid Mesh Instance that renders the tiles and keeps it in sync with the data of the owning Grid Instance."))
class GRIDSYSTEM_API AGridVisual : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGridVisual();
	
	/**
	 * Links the visual to its grid and prepares the mesh instance used to render the tiles.
	 * @param GridInstance Grid this visual represents.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Visual", DisplayName="Initialize Grid Visual",
		meta=(ToolTip="Links the visual to its grid and prepares the mesh instance used to render the tiles."))
	bool InitializeGridVisual(AGridInstance* GridInstance);

	/**
	 * Refreshes the visual of a single tile from its data.
	 * @param Data Data of the tile to update.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Visual", DisplayName="Update Tile Visual",
		meta=(ToolTip="Refreshes the visual of a single tile from its data."))
	void UpdateTileVisual(const FTileData& Data) const;

	/**
	 * Rebuild all the tiles in the visual in a single pass.
	 * @param Tiles Tiles to build.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Visual", DisplayName="Update Tile Visual",
		meta=(ToolTip="Build all tiles in a single pass."))
	void BuildAllTiles(const TMap<FIntPoint, FTileData>& Tiles) const;

	/** Removes every tile visual from the grid. */
	UFUNCTION(BlueprintCallable, Category="Grid | Visual", DisplayName="Destroy Grid Visual",
		meta=(ToolTip="Removes every tile visual from the grid."))
	void DestroyGridVisual() const;
	
	/**
	 * Sets the visual offset applied to the grid tiles relative to the ground.
	 * @param Offset New visual offset, in world units.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Visual",
		DisplayName="Set Grid Offset from Ground",
		meta=(ToolTip="Sets the visual height offset applied to grid tiles above the ground."))
	void SetGridOffsetFromGround(float Offset);
	
	virtual void PostInitProperties() override;
	virtual void BeginDestroy() override;
	virtual void OnConstruction(const FTransform& Transform) override;
protected:
	/** Root component of the actor. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | Visual",
		meta=(ToolTip="Root component of the actor."))
	TObjectPtr<USceneComponent> Scene;

	/** Child actor component that spawns the Grid Mesh Instance. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | Visual", DisplayName="Grid Mesh Instance",
		meta=(ToolTip="Child actor component that spawns the Grid Mesh Instance."))
	TObjectPtr<UChildActorComponent> ChildActor_GridMeshInstance;
	
	UPROPERTY(BlueprintReadOnly, Category="Grid | Debug", DisplayName="Debug Tile Text",
		meta=(ToolTip="Child actor component that spawns the Debug Tile Text."))
	TObjectPtr<UChildActorComponent> ChildActor_DebugTileText;

	/** Grid this visual represents. */
	UPROPERTY(BlueprintReadOnly, Transient, Category="Grid | Visual",
		meta=(ToolTip="Grid this visual represents."))
	TObjectPtr<AGridInstance> Grid;

	/** Mesh instance actor that renders the tiles. */
	UPROPERTY(BlueprintReadOnly, Transient, Category="Grid | Visual",
		meta=(ToolTip="Mesh instance actor that renders the tiles."))
	TObjectPtr<AGridMeshInstance> GridMesh;
	
private:
	void ApplyClassesFromSettings() const;

	
#if WITH_EDITOR
	void OnGridSettingsChanged(UObject* Settings, FPropertyChangedEvent& PropertyChangedEvent);
	FDelegateHandle SettingsChangedHandle;
#endif
};
