// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actions/GridActionBase.h"
#include "GridActionSelectTile.generated.h"


UCLASS()
class GRIDSYSTEM_API UGridActionSelectTile : public UGridActionBase
{
	GENERATED_BODY()
	
public:
	UGridActionSelectTile(const FObjectInitializer& ObjectInitializer);

	/** Multi mode: finishes if MinTiles is respected. Returns false otherwise (stays active). */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions")
	bool ConfirmSelection();

	/** Number of tiles to select: MaxTiles in multi mode, 1 otherwise. For the UI ("2 / 3"). */
	UFUNCTION(BlueprintPure, Category="Grid | Actions")
	int32 GetMaxTiles() const { return bMultiSelect ? MaxTiles : 1; }

	UFUNCTION(BlueprintPure, Category="Grid | Actions")
	int32 GetPickedCount() const { return SelectedByThisAction.Num(); }

	UFUNCTION(BlueprintPure, Category="Grid | Actions")
	int32 GetRemainingTiles() const { return FMath::Max(GetMaxTiles() - GetPickedCount(), 0); }
	
protected:
	virtual void InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext) override;
	virtual void InternalExecute(const FIntPoint& Index) override;
	virtual void InternalDeselect() override;

	/** Override in BP or C++ to restrict which tiles can be picked. Default: any tile that is not NoneValue.
	 * 
	 * @param Tile The tile to check if it is selectable
	 */
	UFUNCTION(BlueprintNativeEvent, Category="Grid | Actions")
	bool IsTileSelectable(const FIntPoint& Tile) const;
	
	virtual bool IsTileSelectable_Implementation(const FIntPoint& Tile) const;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Select Tile")
	bool bClearPreviousSelection = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Select Tile")
	bool bMultiSelect = false;
	
	/** Single mode only. If false, the action stays active after a pick: the next click replaces the previous tile.
	*  The pick is rolled back on deselect (e.g. toggle button released). Useful for debug tools. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Select Tile", meta=(EditCondition="!bMultiSelect", EditConditionHides))
	bool bFinishOnSelect = true;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Select Tile", meta=(EditCondition="bMultiSelect", EditConditionHides, ClampMin="1"))
	int32 MinTiles = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Select Tile", meta=(EditCondition="bMultiSelect", EditConditionHides, ClampMin="1"))
	int32 MaxTiles = 3;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Select Tile", meta=(EditCondition="bMultiSelect", EditConditionHides))
	bool bAutoFinishOnMax = true;
	
	UPROPERTY(BlueprintReadOnly, Category="Select Tile")
	TArray<FIntPoint> SelectedByThisAction;
	
	bool bFinished = false;
};
