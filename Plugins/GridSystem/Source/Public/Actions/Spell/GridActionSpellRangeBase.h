// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actions/GridActionSelectTile.h"
#include "Spell/SpellTypes.h"
#include "GridActionSpellRangeBase.generated.h"


UCLASS()
class GRIDSYSTEM_API UGridActionSpellRangeBase : public UGridActionSelectTile
{
	GENERATED_BODY()
	
public:
	UGridActionSpellRangeBase(const FObjectInitializer& ObjectInitializer);
	
	UFUNCTION(BlueprintPure, Category="Grid | Spell Range")
	const FSpellRangeData_Cast& GetRangeData() const { return RangeData; }
	
	UFUNCTION(BlueprintPure, Category="Grid | Spell Range")
	const FSpellRangeData_Cast& GetAoeData() const { return AoeData; }
	
	UFUNCTION(BlueprintPure, Category="Grid | Spell Range")
	bool IsAoe() const { return bIsAoe; }
	
	UFUNCTION(BlueprintCallable, Category="Grid | Spell Range")
	void SetRangeData(const FSpellRangeData_Cast& NewRangeData);

	UFUNCTION(BlueprintCallable, Category="Grid | Spell Range")
	void SetAoeData(const FSpellRangeData_Cast& NewAoeData);
	
	UFUNCTION(BlueprintPure, Category="Grid | Spell Range")
	bool IsTileInRange(const FIntPoint& Tile) const { return RangeTiles.Contains(Tile); }

protected:
	virtual void InternalDeselect() override;

	UFUNCTION(BlueprintCallable, Category="Grid | Spell Range")
	void ShowRange(const FIntPoint& Origin);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Spell Range")
	void ShowRangeAoe(const FIntPoint& Origin);

	UFUNCTION(BlueprintCallable, Category="Grid | Spell Range")
	void ClearRange();
	
	UFUNCTION(BlueprintCallable, Category="Grid | Spell Range")
	void ClearRangeAoe();

	TArray<FIntPoint> RangeTiles;
	TArray<FIntPoint> AoeTiles;
	bool bIsAoe = false;
private:
	/** Tiles currently marked IsInSpellRange by this action. */
	FSpellRangeData_Cast RangeData;
	FSpellRangeData_Cast AoeData;
};
