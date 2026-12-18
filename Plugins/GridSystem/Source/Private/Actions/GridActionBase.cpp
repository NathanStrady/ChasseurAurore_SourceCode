// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/GridActionBase.h"

UGridActionBase::UGridActionBase(FObjectInitializer const& ObjectInitializer) : Super(ObjectInitializer)
{
	
}

FGridActionContext UGridActionBase::GetActionContext() const
{
	if (!ensureMsgf(Context, TEXT("%s::GetActionContext(): Action is not selected."), *GetNameSafe(this)))
	{
		return FGridActionContext();
	}
	return *Context;
}

void UGridActionBase::SetActionContext(const FGridActionContext& NewContext) const
{
	if (!ensureMsgf(Context, TEXT("%s::SetActionContext(): Action is not selected."), *GetNameSafe(this)))
	{
		return;
	}
	Owner->ReplaceActionContext(NewContext);
}

void UGridActionBase::SetSelectedActor(AActor* NewSelectedActor) const
{
	if (ensureMsgf(Owner, TEXT("%s::SetSelectedActor(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->SetSelectedActor(NewSelectedActor);
	}
}

void UGridActionBase::SetSelectedPath(const TArray<FIntPoint>& Path) const
{
	if (ensureMsgf(Owner, TEXT("%s::SetSelectedPath(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->SetSelectedPath(Path);
	}
}

void UGridActionBase::SetHoveredActor(AActor* NewHoveredActor) const
{
	if (ensureMsgf(Owner, TEXT("%s::SetHoveredActor(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->SetHoveredActor(NewHoveredActor);
	}
}

void UGridActionBase::SetHoveredTile(const FIntPoint& Tile) const
{
	if (ensureMsgf(Owner, TEXT("%s::AddSelectedTile(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->SetHoveredTile(Tile);
	}
}

void UGridActionBase::AddSelectedTile(const FIntPoint& Tile) const
{
	if (ensureMsgf(Owner, TEXT("%s::AddSelectedTile(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->AddSelectedTile(Tile);
	}
}

void UGridActionBase::RemoveSelectedTile(const FIntPoint& Tile) const
{
	if (ensureMsgf(Owner, TEXT("%s::RemoveSelectedTile(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->RemoveSelectedTile(Tile);
	}
}

bool UGridActionBase::RemoveLastSelectedTile(const FIntPoint& Tile) const
{
	if (!ensureMsgf(Owner, TEXT("%s::RemoveLastSelectedTile(): Action is not selected."), *GetNameSafe(this)))
	{
		return false;
	}
	return Owner->RemoveLastSelectedTile(Tile);
}

void UGridActionBase::ClearSelectedTiles() const
{
	if (ensureMsgf(Owner, TEXT("%s::ClearSelectedTiles(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->ClearSelectedTiles();
	}
}

void UGridActionBase::SetOriginTile(const FIntPoint& NewOriginTile) const
{
	if (ensureMsgf(Owner, TEXT("%s::SetOriginTile(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->SetOriginTile(NewOriginTile);
	}
}

void UGridActionBase::SetMaxPathCost(const int32 NewMaxPathCost) const
{
	if (ensureMsgf(Owner, TEXT("%s::SetMaxPathCost(): Action is not selected."), *GetNameSafe(this)))
	{
		Owner->SetMaxPathCost(NewMaxPathCost);
	}
}

void UGridActionBase::Execute(const FIntPoint& Index)
{
	InternalExecute(Index);
}

void UGridActionBase::Select(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext)
{
	InternalSelect(InOwner, InGrid, InContext);
}

void UGridActionBase::Deselect()
{
	InternalDeselect();
}

void UGridActionBase::HoveredTileChanged(const FIntPoint& InHoveredTile)
{
	InternalHoveredTileChanged(InHoveredTile);
}

void UGridActionBase::Finish()
{
	if (!bIsActive || bResultReported)
	{
		return;
	}
	
	bResultReported = true;
	OnGridActionCompleted.Broadcast();	
}

void UGridActionBase::Cancel()
{
	if (!bIsActive || bResultReported)
	{
		return;
	}
	
	bResultReported = true;
	OnGridActionCanceled.Broadcast();
}

void UGridActionBase::InternalExecute(const FIntPoint& Index)
{
	if (!IsActive())
	{
		return;
	}

	BP_Execute(Index);
}


void UGridActionBase::InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext)
{
	if (!ensureMsgf(InOwner, TEXT("UGridAction::Select(): The owner is invalid.")))
	{
		return;
	}
	
	Owner = InOwner;
	Grid = InGrid;
	Context = &InContext;
	bIsActive = true;
	bResultReported = false;
	BP_Select();
}

void UGridActionBase::InternalHoveredTileChanged(const FIntPoint& InHoveredTile)
{
	if (!IsActive())
	{
		return;
	}
	
	SetHoveredTile(InHoveredTile);
	BP_HoveredTileChanged(InHoveredTile);
}

void UGridActionBase::InternalDeselect()
{
	if (!bIsActive)
	{
		return;
	}
	
	bIsActive = false;

	BP_Deselect();

	Owner = nullptr;
	Grid = nullptr;
	Context = {};
}



