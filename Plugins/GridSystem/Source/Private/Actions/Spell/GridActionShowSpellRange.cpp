// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/Spell/GridActionShowSpellRange.h"

UGridActionShowSpellRange::UGridActionShowSpellRange(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	bExecuteActionOnHover = false;
}

void UGridActionShowSpellRange::InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid,
	const FGridActionContext& InContext)
{
	Super::InternalSelect(InOwner, InGrid, InContext);
}


void UGridActionShowSpellRange::InternalHoveredTileChanged(const FIntPoint& InHoveredTile)
{
	Super::InternalHoveredTileChanged(InHoveredTile);
	ShowRangeAoe(InHoveredTile);
}

void UGridActionShowSpellRange::InternalExecute(const FIntPoint& Index)
{
	ShowRange(Index);
	Super::InternalExecute(Index);
}

