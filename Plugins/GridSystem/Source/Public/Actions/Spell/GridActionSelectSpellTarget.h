// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GridActionSpellRangeBase.h"
#include "GridActionSelectSpellTarget.generated.h"

/**
 * Targeting action: the range is locked on the origin given by the context (FGridActionContext::OriginTile)
 * and a confirm on a tile inside the range completes the action with that tile.
 * Out-of-range clicks are ignored, the action stays armed.
 */
UCLASS()
class GRIDSYSTEM_API UGridActionSelectSpellTarget : public UGridActionSpellRangeBase
{
	GENERATED_BODY()

public:
	UGridActionSelectSpellTarget(const FObjectInitializer& ObjectInitializer);

protected:
	virtual void InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext) override;
	virtual void InternalHoveredTileChanged(const FIntPoint& InHoveredTile) override;
	virtual void InternalExecute(const FIntPoint& Index) override;
	virtual bool IsTileSelectable_Implementation(const FIntPoint& Tile) const override;
};
