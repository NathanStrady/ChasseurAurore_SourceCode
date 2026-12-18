// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/GridInteractionComponent.h"
#include "Actions/GridActionBase.h"
#include "DeveloperSettings/GridSettings.h"
#include "Grid/GridInstance.h"
#include "Grid/GridMeshInstance.h"
#include "Grid/Interactable/GridInteractable.h"
#include "Kismet/GameplayStatics.h"


UGridInteractionComponent::UGridInteractionComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
}


// Called when the game starts
void UGridInteractionComponent::BeginPlay()
{
	Super::BeginPlay();
	if (!Grid)
	{
		Grid = Cast<AGridInstance>(UGameplayStatics::GetActorOfClass(this, AGridInstance::StaticClass()));
	}
	
	OwningController = GetOwner<APlayerController>();
	ensureMsgf(OwningController, TEXT("UGridInteractionComponent::BeginPlay(): Owner is not a PlayerController"));
}

AActor* UGridInteractionComponent::GetActorUnderCursor() const
{
	if (!IsValid(OwningController) || !IsValid(Grid))
	{
		return nullptr;
	}

	const UGridSettings* Settings = GetDefault<UGridSettings>();
	if (!ensureMsgf(Settings,TEXT("GetActorUnderCursor: Settings is invalid.")))
	{
		return nullptr;
	}
	
	const FIntPoint TileIndex = Grid->GetTileIndexUnderCursor(0);
	const FTileData* TileData = Grid->GetGridTileMap().Find(TileIndex);
	if (!TileData)
	{
		return nullptr;
	}
	
	return TileData->GetActorOnTile();
}

void UGridInteractionComponent::UpdateTileUnderCursor()
{
	checkf(Grid, TEXT("Grid is invalid."));
	if (Grid->GetGridTileMap().IsEmpty())
	{
		return;
	}

	SetHoveredActor(GetActorUnderCursor());

	const FIntPoint NewHoveredTile = Grid->GetTileIndexUnderCursor(0);
	if (ActionContext.HoveredTile == NewHoveredTile)
	{
		return;
	}

	SetHoveredTile(NewHoveredTile);
	if (bIsHoverExecutionInputDown && IsValid(SelectedAction) && SelectedAction->IsActive()
		&& SelectedAction->CanExecuteActionOnHover())
	{
		LastExecutedTile = ActionContext.HoveredTile;
		SelectedAction->Execute(ActionContext.HoveredTile);
	}
}

void UGridInteractionComponent::DoGridAction()
{
	if (!SelectedAction)
	{
		UE_LOG(LogTemp, Verbose, TEXT("%s::DoGridAction(): Ignored, no action selected."), *GetNameSafe(this));
		return;
	}

	if (!SelectedAction->IsActive())
	{
		return;
	}

	const FIntPoint Tile = ActionContext.HoveredTile;

	// Already executed on this tile during this press (by hover execution or a previous call).
	if (bIsHoverExecutionInputDown && SelectedAction->CanExecuteActionOnHover() && Tile == LastExecutedTile)
	{
		return;
	}

	LastExecutedTile = Tile;
	SelectedAction->Execute(Tile);
}


void UGridInteractionComponent::SetHoverExecution(const bool bInIsHoverExecutionInputDown)
{
	bIsHoverExecutionInputDown = bInIsHoverExecutionInputDown;
	if (!bInIsHoverExecutionInputDown)
	{
		LastExecutedTile = FIntPoint::NoneValue;
	}
}

void UGridInteractionComponent::ReplaceActionContext(const FGridActionContext& NewContext)
{
	const FIntPoint CurrentHoveredTile = ActionContext.HoveredTile;
	ActionContext = NewContext;
	ActionContext.HoveredTile = CurrentHoveredTile;
	SetHoveredActor(NewContext.HoveredActor);
	SetSelectedActor(NewContext.SelectedActor);
}

void UGridInteractionComponent::CancelSelectedAction()
{
	if (SelectedAction && SelectedAction->IsActive())
	{
		SelectedAction->Cancel(); 
	}
}

void UGridInteractionComponent::DeselectCurrentAction()
{
	if (!SelectedAction) return;
	SelectedAction->OnGridActionCompleted.RemoveAll(this);
	SelectedAction->OnGridActionCanceled.RemoveAll(this);
	SelectedAction->Deselect();
	SelectedAction = nullptr;
}

void UGridInteractionComponent::InternalSelectedActionCompleted()
{
	const FGridActionContext Result = ActionContext;
	DeselectCurrentAction();
	OnSelectedActionChanged.Broadcast(nullptr);
	OnActionCompleted.Broadcast(Result);
}

void UGridInteractionComponent::InternalSelectedActionCancelled()
{
	DeselectCurrentAction();
	OnSelectedActionChanged.Broadcast(nullptr);
	OnActionCanceled.Broadcast();
}

void UGridInteractionComponent::SetSelectedAction(UGridActionBase* Action, const FGridActionContext& Seed)
{
	DeselectCurrentAction();
	const FIntPoint Hovered = ActionContext.HoveredTile;
	ActionContext = {};
	ActionContext.HoveredTile = Hovered;
	ActionContext.HoveredActor = HoveredActor.Get();
	ActionContext.SelectedActor = SelectedActor.Get();
	ActionContext.OriginTile = Seed.OriginTile;
	ActionContext.MaxPathCost = Seed.MaxPathCost;
	
	if (Seed.SelectedActor)
	{
		SetSelectedActor(Seed.SelectedActor); 
	}
	
	if (Action)
	{
		SelectedAction = Action;
		SelectedAction->OnGridActionCompleted.AddUObject(this, &UGridInteractionComponent::InternalSelectedActionCompleted);
		SelectedAction->OnGridActionCanceled.AddUObject(this, &UGridInteractionComponent::InternalSelectedActionCancelled);
		SelectedAction->Select(this, Grid, ActionContext);
	}

	OnSelectedActionChanged.Broadcast(SelectedAction);
}

void UGridInteractionComponent::SetSelectedPath(const TArray<FIntPoint>& Path)
{
	ActionContext.SelectedPath = Path;
}

void UGridInteractionComponent::SetHoveredTile(const FIntPoint& Tile)
{
	if (!IsValid(Grid) || ActionContext.HoveredTile == Tile)
	{
		return;
	}

	Grid->RemoveStateFromTile(ActionContext.HoveredTile, ETileState::Hovered);
	ActionContext.HoveredTile = Tile;

	if (IsValid(SelectedAction) && SelectedAction->IsActive() && Tile != FIntPoint::NoneValue)
	{
		SelectedAction->HoveredTileChanged(Tile);
	}

	Grid->AddStateToTile(Tile, ETileState::Hovered);
	OnHoveredTileChanged.Broadcast();
}

void UGridInteractionComponent::AddSelectedTile(const FIntPoint& Tile)
{
	ActionContext.SelectedTiles.Add(Tile);
}

void UGridInteractionComponent::RemoveSelectedTile(const FIntPoint& Tile)
{
	ActionContext.SelectedTiles.Remove(Tile);
}

bool UGridInteractionComponent::RemoveLastSelectedTile(const FIntPoint& Tile)
{
	const int32 LastIndex = ActionContext.SelectedTiles.FindLast(Tile);
	if (LastIndex == INDEX_NONE)
	{
		return false;
	}

	ActionContext.SelectedTiles.RemoveAt(LastIndex);
	return true;
}

void UGridInteractionComponent::ClearSelectedTiles()
{
	ActionContext.SelectedTiles.Reset();
}

void UGridInteractionComponent::SetOriginTile(const FIntPoint& NewOriginTile)
{
	ActionContext.OriginTile = NewOriginTile;
}

void UGridInteractionComponent::SetMaxPathCost(const int32 NewMaxPathCost)
{
	ActionContext.MaxPathCost = NewMaxPathCost;
}

void UGridInteractionComponent::SetSelectedActor(AActor* NewSelectedActor)
{
	AActor* Previous = SelectedActor.Get();
	if (Previous == NewSelectedActor)
	{
		return;
	}

	SelectedActor = NewSelectedActor;
	ActionContext.SelectedActor = NewSelectedActor;
	if (IsValid(Previous) && Previous->Implements<UGridInteractable>())
	{
		IGridInteractable::Execute_OnGridSelectionChanged(Previous, false);
	}
	if (IsValid(NewSelectedActor) && NewSelectedActor->Implements<UGridInteractable>())
	{
		IGridInteractable::Execute_OnGridSelectionChanged(NewSelectedActor, true);
	}
}

void UGridInteractionComponent::SetHoveredActor(AActor* NewHoveredActor)
{
	AActor* Previous = HoveredActor.Get();
	if (Previous == NewHoveredActor)
	{
		return;
	}
	
	HoveredActor = NewHoveredActor;
	ActionContext.HoveredActor = NewHoveredActor;

	if (IsValid(Previous) && Previous->Implements<UGridInteractable>())
	{
		IGridInteractable::Execute_OnGridHoverChanged(Previous, false);
	}
	if (IsValid(NewHoveredActor) && NewHoveredActor->Implements<UGridInteractable>())
	{
		IGridInteractable::Execute_OnGridHoverChanged(NewHoveredActor, true);
	}
}







