// Fill out your copyright notice in the Description page of Project Settings.

#include "Actions/Spell/GridActionSelectSpellTarget.h"

#include "Component/ActorGridMovementComponent.h"
#include "Grid/GridInstance.h"

UGridActionSelectSpellTarget::UGridActionSelectSpellTarget(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

void UGridActionSelectSpellTarget::InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid,
                                                  const FGridActionContext& InContext)
{
	Super::InternalSelect(InOwner, InGrid, InContext);
	if (!ensureMsgf(GetRangeData().IsSet(), TEXT("%s::InternalSelect(): RangeData is not set, no tile will be selectable."), *GetNameSafe(this)))
	{
		return;
	}
	
	const bool bHasOrigin = InContext.OriginTile.X != INDEX_NONE && InContext.OriginTile.Y != INDEX_NONE;
	if (!ensureMsgf(bHasOrigin, TEXT("%s::InternalSelect(): No OriginTile in the context."), *GetNameSafe(this)))
	{
		return;
	}
	
	ShowRange(InContext.OriginTile);
	ShowRangeAoe(InContext.HoveredTile);
}

void UGridActionSelectSpellTarget::InternalHoveredTileChanged(const FIntPoint& InHoveredTile)
{
	Super::InternalHoveredTileChanged(InHoveredTile);
	
	AActor* Actor = Context->SelectedActor;
	
	// Compute actor direction for the attack.
	if (RangeTiles.Contains(InHoveredTile))
	{
		if (Actor)
		{
			const FIntPoint Step = InHoveredTile - Context->OriginTile;
		
			FVector Dir;
			if (UGridUtilities::GetWorldStepDirection(Grid, Context->OriginTile, Step, Dir))
			{
				Actor->SetActorRotation(Dir.Rotation());
			}
		}
	}
	
	if (!IsAoe())
	{
		return;
	}
	
	if (IsTileInRange(InHoveredTile))
	{
		ShowRangeAoe(InHoveredTile);
	}
	else
	{
		ClearRangeAoe();
	}
}

void UGridActionSelectSpellTarget::InternalExecute(const FIntPoint& Index)
{
	if (IsAoe())
	{
		for (const auto& Target : AoeTiles)
		{
			AddSelectedTile(Target);
			SelectedByThisAction.Add(Target);
		}
	} else
	{
		AddSelectedTile(Index);
		SelectedByThisAction.Add(Index);
	}
	Super::InternalExecute(Index);
}

bool UGridActionSelectSpellTarget::IsTileSelectable_Implementation(const FIntPoint& Tile) const
{
	return IsTileInRange(Tile);
}
