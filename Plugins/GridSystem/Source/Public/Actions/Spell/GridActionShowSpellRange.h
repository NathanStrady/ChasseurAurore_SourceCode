// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Actions/GridActionSelectTile.h"
#include "GridActionSpellRangeBase.h"
#include "GridActionShowSpellRange.generated.h"

/**
 * Debug action: places the spell range freely on the grid.
 * The range follows the hovered tile (if bPreviewOnHover) and a click drops it.
 * Never completes by itself, it stays armed until another action replaces it.
 */
UCLASS()
class GRIDSYSTEM_API UGridActionShowSpellRange : public UGridActionSpellRangeBase
{
	GENERATED_BODY()

public:
	UGridActionShowSpellRange(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext) override;
	virtual void InternalHoveredTileChanged(const FIntPoint& InHoveredTile) override;
	virtual void InternalExecute(const FIntPoint& Index) override;

	/** The range follows the hovered tile. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Spell Range")
	bool bPreviewOnHover = false;
};
