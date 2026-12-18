// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "GridPathUtils.generated.h"

class AGridInstance;

UCLASS()
class GRIDSYSTEM_API UGridPathUtils : public UBlueprintFunctionLibrary
{
	GENERATED_BODY()
	
public:
	/**
	 * Finds the cheapest walk path with A*, without leaving any generated data behind.
	 * For callers that don't display anything (AI, scripts). Don't call it while a player
	 * grid action is using the same AGridPathfinding.
	 * 
	 * @param Grid Current grid instance for the pathfinding.
	 * @param From Starting point of the path.
 	 * @param To Ending point of the path.
	 * @param MaxPathLength Max Length of the path.
	 * @param OutPath Tile indexes from From to To (From not included, To included).
	 * @return True if a path was found.
	 */
	UFUNCTION(BlueprintCallable, Category = "Grid | Pathfinding")
	static bool FindWalkPath(AGridInstance* Grid, const FIntPoint& From, const FIntPoint& To, int32 MaxPathLength,
							 TArray<FIntPoint>& OutPath);

	/**
	 * Builds the tile path of a straight movement (push, pull), ignoring terrain cost and obstacles.
	 * 
	 * @param OutPath Tile indexes from From to To (From not included, To included).
	 * @return False if From == To or if the two tiles are not aligned on an axis.
	 */
	UFUNCTION(BlueprintPure, Category = "Grid | Pathfinding")
	static bool BuildStraightPath(const FIntPoint& From, const FIntPoint& Dir, const int32 Length, TArray<FIntPoint>& OutPath);
};
