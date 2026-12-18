// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Kismet/BlueprintFunctionLibrary.h"
#include "SpellPatternUtilities.generated.h"

struct FSpellRangeData_Cast;
class AGridInstance;
enum class ESpellRangeData_Pattern : uint8;

/**
 * Pure helpers that compute which tiles a spell pattern covers (range, AoE, enemy telegraphs).
 * Nothing here displays or modifies the grid: callers decide what to do with the returned tiles
 * (show them, score them for AI, resolve hits).
 */
UCLASS()
class GRIDSYSTEM_API USpellPatternUtilities : public UBlueprintFunctionLibrary
{
    GENERATED_BODY()
    
public:
    /**
     * Dispatches to the matching GetPattern_* function.
     * Tiles are not clipped to the grid: use GetTilesInGrid for that.
     *
     * @param OriginIndex Center tile of the pattern.
     * @param RangePattern Pattern shape to compute.
     * @param RangeMinMax Min (X) and max (Y) distance from the origin.
     * @param Direction Used for the ray, indicate the direction of the attack.
     * @return Tiles covered by the pattern.
     */
	    UFUNCTION(BlueprintCallable, Category = "Spell", meta = (AutoCreateRefTerm = "Direction"))
     static TArray<FIntPoint> GetIndexesFromPatternAndRange(const FIntPoint& OriginIndex, ESpellRangeData_Pattern RangePattern, const FIntPoint& RangeMinMax, const FIntPoint& Direction);
    
    /** Pattern "None". 
     * 
     * @param OriginIndex Center tile. 
     * @param RangeMinMax Min (X) / max (Y) distance. */
    UFUNCTION(BlueprintCallable, Category = "Spell | Pattern")
    static TArray<FIntPoint> GetPattern_None(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax);

    /** Pattern "Line": straight lines from the origin. 
     * 
     * @param OriginIndex Center tile. 
     * @param RangeMinMax Min (X) / max (Y) distance. */
    UFUNCTION(BlueprintCallable, Category = "Spell | Pattern")
    static TArray<FIntPoint> GetPattern_Line(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax);
 
    /**
    * Pattern "Ray": a single straight line from the origin, in one direction (no cross).
    * @param OriginIndex Start tile.
    * @param RangeMinMax Min (X) / max (Y) distance, both inclusive.
    * @param Direction Direction of the line. Each component is reduced to its sign, so (3,0) and (1,0) are the same.
    *      
    */
    UFUNCTION(BlueprintCallable, Category = "Spell|Pattern")
    static TArray<FIntPoint> GetPattern_Ray(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax, const FIntPoint& Direction);
 
    /**
    * Pattern "Sweep": a row of three tiles perpendicular to the direction, at each distance in the range.
    * With RangeMinMax = (1,1) this is the three tiles in front of the origin.
    * @param OriginIndex Start tile.
    * @param RangeMinMax Min (X) / max (Y) distance, both inclusive.
    * @param Direction Facing direction. Each component is reduced to its sign.
    */
    UFUNCTION(BlueprintCallable, Category = "Spell|Pattern")
    static TArray<FIntPoint> GetPattern_Sweep(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax, const FIntPoint& Direction);

    /** Pattern "Diagonal": the four diagonals from the origin. 
     * 
     * @param OriginIndex Center tile. 
     * @param RangeMinMax Min (X) / max (Y) distance. */
    UFUNCTION(BlueprintCallable, Category = "Spell | Pattern")
    static TArray<FIntPoint> GetPattern_Diagonal(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax);

    /** Pattern "Half Diagonal": a subset of the diagonals from the origin. 
     * 
     * @param OriginIndex Center tile. 
     * @param RangeMinMax Min (X) / max (Y) distance. */
    UFUNCTION(BlueprintCallable, Category = "Spell | Pattern")
    static TArray<FIntPoint> GetPattern_HalfDiagonal(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax);

    /** Pattern "Star": lines and diagonals combined. 
     * 
     * @param OriginIndex Center tile. 
     * @param RangeMinMax Min (X) / max (Y) distance. */
    UFUNCTION(BlueprintCallable, Category = "Spell | Pattern")
    static TArray<FIntPoint> GetPattern_Star(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax);

    /** Pattern "Diamond": every tile within a Manhattan distance of the origin.
     * 
     * @param OriginIndex Center tile. 
     * @param RangeMinMax Min (X) / max (Y) distance. */
    UFUNCTION(BlueprintCallable, Category = "Spell | Pattern")
    static TArray<FIntPoint> GetPattern_Diamond(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax);

    /** Pattern "Square": every tile within a Chebyshev distance of the origin.
     * 
     * @param OriginIndex Center tile. 
     * @param RangeMinMax Min (X) / max (Y) distance. */
    UFUNCTION(BlueprintCallable, Category = "Spell | Pattern")
    static TArray<FIntPoint> GetPattern_Square(const FIntPoint& OriginIndex, const FIntPoint& RangeMinMax);
    
    /**
     * Tiles covered by the cast data's pattern and range from an origin, clipped to the grid bounds.
     * Only the bounds are checked, not walkability or occupancy.
     *
     * @param Grid Grid used to clip the tiles. Returns an empty array if invalid.
     * @param Origin Center tile of the pattern. Returns an empty array if NoneValue.
     * @param CastData Pattern and min/max range to apply. Returns an empty array if not set.
     * @param Direction Used for the ray, indicate the direction of the attack.
     * @return Tiles covered by the pattern that lie inside the grid.
     */
    UFUNCTION(BlueprintPure, Category = "Spell | Pattern", meta = (ToolTip="Tiles covered by the cast data's pattern and range from an origin, clipped to the grid bounds."))
    static TArray<FIntPoint> GetTilesInGrid(const AGridInstance* Grid, const FIntPoint& Origin, const FSpellRangeData_Cast& CastData, const FIntPoint& Direction);
};

