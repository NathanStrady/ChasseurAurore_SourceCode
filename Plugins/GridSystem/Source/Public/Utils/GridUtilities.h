// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GridUtilities.generated.h"

enum class ESpellRangeData_Pattern : uint8;
class AGridInstance;
struct FTileData;

UENUM(BlueprintType)
enum class EGridMovementMode : uint8
{
	Cardinal UMETA(DisplayName = "Cardinal (4 directions)"),
	Diagonal UMETA(DisplayName = "Diagonal (8 directions)"),
};


UCLASS()
class GRIDSYSTEM_API UGridUtilities : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Math")
	static void SnapVectorToVector(const FVector& V1, const FVector& V2, FVector& Out);
	
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Math", DisplayName="Is Even (Float)")
	static bool IsFloatEven(float Value);

	UFUNCTION(BlueprintPure, Category="Grid Utilities | Math", DisplayName="Is Even (Int)")
	static bool IsIntEven(int32 Value);
	
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Grid", DisplayName="Is Tile Type Walkable")
	static bool IsTileTypeWalkable(const FTileData& Data);
	
	/** Grid direction from Start toward Target (each component reduced to its sign). ZeroValue if same tile. */
	UFUNCTION(BlueprintPure, Category = "Grid | Utilities")
	static FIntPoint GetDirectionToTile(const FIntPoint& Start, const FIntPoint& Target)
	{
		return FIntPoint(FMath::Sign(Target.X - Start.X), FMath::Sign(Target.Y - Start.Y));
	}
	
	/**
	 * Minimum estimated cost between two tiles (A* heuristic), for the given movement mode.
	 *
	 * @param Start Tile the estimate starts from.
	 * @param Target Tile the estimate goes to.
	 * @param MovementMode Movement rules, which pick the heuristic (Manhattan, Chebyshev or Octile).
	 *
	 * @return Minimum estimated cost from Start to Target.
	 */
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Pathfinding", DisplayName="Get Minimum Cost Between Tiles")
	static int32 GetMinimumCostBetweenTwoTiles(const FIntPoint& Start, const FIntPoint& Target,
	                                           EGridMovementMode MovementMode = EGridMovementMode::Cardinal);
	
	/**
	 * Unit direction from Start to Target, to push something away from Start.
	 * Cardinal mode keeps the dominant axis only (ties go to X), diagonal modes allow 8 directions.
	 *
	 * @param Start Tile the push comes from (e.g. the caster).
	 * @param Target Tile of the pushed unit.
	 * @param MovementMode Decides whether diagonal directions are allowed.
	 *
	 * @return Direction with components in {-1, 0, 1}. (0, 0) if Start equals Target.
	 */
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Grid", DisplayName="Get Push Direction")
	static FIntPoint GetPushDirection(const FIntPoint& Start, const FIntPoint& Target,
	                                  EGridMovementMode MovementMode = EGridMovementMode::Cardinal);
	
	/**
	 * Computes the normalized world-space direction (Z = 0) of one grid step from FromIndex.
	 * Uses the tile at FromIndex + Step when it exists, otherwise the tile at FromIndex - Step,
	 * so it still works when the step leads outside the grid.
	 *
	 * @param Grid Grid used to convert indices to world locations.
	 * @param FromIndex Origin tile. Must exist in the grid.
	 * @param Step Grid direction to convert (e.g. (1, 0)). Must not be zero.
	 * @param OutDirection Normalized world direction of the step, or zero on failure.
	 * @return False if the grid is invalid, FromIndex does not exist, Step is zero, or neither neighbor tile exists.
	 */
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Grid")
	static bool GetWorldStepDirection(const AGridInstance* Grid, const FIntPoint& FromIndex, const FIntPoint& Step, FVector& OutDirection);

	/**
	 * Projects a grid index onto a direction (dot product).
	 *
	 * @param Index Grid index to project.
	 * @param Direction Grid direction. Not normalized: a diagonal direction scales the result.
	 * @return Signed position of Index along Direction.
	 */
	UFUNCTION(BlueprintPure, Category="Grid Utilities| Grid")
	static int32 GetProjectionOnDirection(const FIntPoint& Index, const FIntPoint& Direction);
	
	/**
	 * World location of a tile (grid conversion + Z offset).
	 *
	 * @param Grid Grid used for the tile to world conversion.
	 * @param Tile Tile index position in the grid.
	 * @param ZOffset Offset added to the Z of the tile location (e.g. battler ground offset).
	 * @param OutLocation World location of the tile, only valid if the function returns true.
	 *
	 * @return False if Grid is invalid, true otherwise.
	 */
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Conversion", DisplayName="Get World Location From Tile")
	static bool GetWorldLocationFromTile(AGridInstance* Grid, const FIntPoint& Tile, float ZOffset, FVector& OutLocation);

	/**
	 * World locations for a list of tiles, same order. Invalid tiles are skipped.
	 *
	 * @param Grid Grid used for the tile to world conversion.
	 * @param Tiles Tile index positions to convert (e.g. a path).
	 * @param ZOffset Offset added to the Z of every location (e.g. battler ground offset).
	 *
	 * @return World locations, empty if Grid is invalid. Can be shorter than Tiles if some were skipped.
	 */
	UFUNCTION(BlueprintPure, Category="Grid Utilities | Conversion", DisplayName="Get World Path From Tiles")
	static TArray<FVector> GetWorldPathFromTiles(AGridInstance* Grid, const TArray<FIntPoint>& Tiles, float ZOffset = 0.f);

private:
	template<typename T>
	static bool IsEven(const T Value);
};


template <typename T>
bool UGridUtilities::IsEven(const T Value)
{
	if constexpr (std::is_floating_point_v<T>)
	{
		return FMath::IsNearlyZero(FMath::Fmod(Value, static_cast<T>(2)));
	}
	else
	{
		return (Value % 2) == 0;
	}
}
