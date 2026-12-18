// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GridInteractionComponent.h"
#include "UObject/Object.h"
#include "GridActionBase.generated.h"

class UGridFeedback;
class AGridInstance;
class UGridInteractionComponent;

/**
 * Base class of an action that can be used on a grid (tile selection, targeting, movement...).
 *
 * Actions are owned by a UGridInteractionComponent, which acts as the invoker:
 * it selects an action, forwards hover changes to it and executes it on a tile.
 *
 * Lifecycle: Select -> (HoveredTileChanged / Execute)* -> Finish or Cancel -> Deselect.
 * An action reports its outcome at most once per selection, through OnGridActionCompleted
 * or OnGridActionCanceled. The listener (component or parent composite) is then responsible
 * for deselecting it.
 *
 */
UCLASS(Abstract, Blueprintable, BlueprintType, EditInlineNew, DefaultToInstanced, DisplayName="Grid Action", meta=(ToolTip="Base class of an action that can be used on a grid (tile selection, targeting, movement...)."))
class GRIDSYSTEM_API UGridActionBase : public UObject
{
	GENERATED_BODY()

public:
	UGridActionBase(FObjectInitializer const& ObjectInitializer);
	
	/** Returns a copy of the shared context (read only from BP). */
	UFUNCTION(BlueprintPure, Category="Grid | Actions | Context")
	FGridActionContext GetActionContext() const;

	/**
	 * Replaces the whole shared context in one go.
	 * HoveredTile is kept as is (driven by the cursor). HoveredActor and SelectedActor go through
	 * the owner, so IGridInteractable listeners are notified.
	 * Prefer the individual setters below: replacing SelectedTiles while an action tracks an index into it
	 * (e.g. UGridActionSelectTile::FirstTileIndex) invalidates that index.
	 *
	 * @param NewContext Context to apply.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void SetActionContext(const FGridActionContext& NewContext) const;

	/**
	 * Sets the selected actor through the owning interaction component.
	 * Notifies the previous and the new actor if they implement IGridInteractable.
	 *
	 * @param NewSelectedActor Actor to select. Pass nullptr to clear the selection.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void SetSelectedActor(AActor* NewSelectedActor) const;
	
	UFUNCTION(BlueprintCallable)
	void SetSelectedPath(const TArray<FIntPoint>& Path) const;

	/**
	 * Sets the hovered actor through the owning interaction component.
	 * Notifies the previous and the new actor if they implement IGridInteractable.
	 *
	 * @param NewHoveredActor Actor to hover. Pass nullptr to clear the hover.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void SetHoveredActor(AActor* NewHoveredActor) const;

	/**
	 * Asks the owning interaction component to change the hovered tile.
	 * The component updates the tile states on the grid, forwards the change to the selected action
	 * and broadcasts OnHoveredTileChanged. Normally driven by the cursor: use it only for programmatic hover.
	 *
	 * @param Tile Grid coordinates of the tile to hover (FIntPoint::NoneValue for none).
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void SetHoveredTile(const FIntPoint& Tile) const;

	/**
	 * Appends a tile to the selected tiles of the context.
	 * Duplicates are allowed: a tile can be selected by several steps of a composite action.
	 *
	 * @param Tile Grid coordinates of the tile to add.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void AddSelectedTile(const FIntPoint& Tile) const;

	/**
	 * Removes every occurrence of a tile from the selected tiles.
	 * Use RemoveLastSelectedTile to only undo the most recent selection.
	 *
	 * @param Tile Grid coordinates of the tile to remove.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void RemoveSelectedTile(const FIntPoint& Tile) const;

	/**
	 * Removes the most recent occurrence of a tile from the selected tiles.
	 * Leaves earlier occurrences (e.g. from previous steps) untouched.
	 *
	 * @param Tile Grid coordinates of the tile to remove.
	 * @return True if the tile was found and removed.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	bool RemoveLastSelectedTile(const FIntPoint& Tile) const;

	/**
	 * Empties the selected tiles of the context, including those added by previous steps.
	 * Do not call it while an action is tracking an index into the array.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void ClearSelectedTiles() const;

	/**
	 * Sets the tile the action starts from (e.g. the tile of the acting battler).
	 *
	 * @param NewOriginTile Grid coordinates of the origin (FIntPoint::NoneValue for none).
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void SetOriginTile(const FIntPoint& NewOriginTile) const;

	/**
	 * Sets the maximum path cost for actions with a range.
	 *
	 * @param NewMaxPathCost Maximum cost. A negative value means no limit.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions | Context")
	void SetMaxPathCost(int32 NewMaxPathCost) const;
	
	/** Returns true if the interaction component should execute this action on hover while the hover-execution input is held. */
	UFUNCTION(BlueprintPure, Category="Grid | Actions")
	bool CanExecuteActionOnHover() const { return bExecuteActionOnHover; }

	/** Returns true if this action is selected and has not reported its outcome yet (still waiting for input). */
	UFUNCTION(BlueprintPure, Category="Grid | Actions")
	bool IsActive() const { return bIsActive && !bResultReported; }
	
	/**
	 * Execute this action on the given tile.
	 * Called by the interaction component (e.g. on click).
	 *
	 * @param Index Grid coordinates of the tile the action is executed on.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions")
	void Execute(const FIntPoint& Index);
	
	/**
	 * Report that this action is done.
	 * Broadcasts OnGridActionCompleted once. Call it last: the listener will deselect
	 * this action, which clears Owner and Grid.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Actions")
	void Finish();
	
	/**
	 * Abort this action (e.g. right click, cancel button, escape key).
	 * Public so the interaction component can cancel the selected action from an input.
	 * Broadcasts OnGridActionCanceled once. Ignored if the action is not active.
	*/
	UFUNCTION(BlueprintCallable, Category="Grid | Actions")
	void Cancel();

	/**
	 * Called when this action becomes the selected one.
	 * Caches the owner and the grid, and lets the action set up its state (e.g. show a range preview).
	 *
	 * @param InOwner Interaction component that owns this action.
	 * @param InGrid Grid this action operates on.
	 * @param InContext
	 */
	void Select(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext);

	/** Called when this action stops being the selected one. Use it to clean up any preview. */
	void Deselect();

	/**
	 * Called when the hovered tile changes while this action is selected.
	 * Typically used to update a preview (e.g. display the path to the hovered tile).
	 * Ignored if the action is not active.
	 *
	 * @param InHoveredTile Grid coordinates of the newly hovered tile.
	 */
	void HoveredTileChanged(const FIntPoint& InHoveredTile);
	
	DECLARE_MULTICAST_DELEGATE(FOnGridActionCompletedSignature);
	FOnGridActionCompletedSignature OnGridActionCompleted;
	
	DECLARE_MULTICAST_DELEGATE(FOnGridActionCanceledSignature);
	FOnGridActionCanceledSignature OnGridActionCanceled;
	
protected:
	/** Blueprint hook called when this action becomes the selected one. */
	UFUNCTION(BlueprintImplementableEvent, Category="Grid | Actions", DisplayName="Select")
	void BP_Select();

	/** Blueprint hook called when this action stops being the selected one. */
	UFUNCTION(BlueprintImplementableEvent, Category="Grid | Actions", DisplayName="Deselect")
	void BP_Deselect();

	/** Blueprint hook called when the hovered tile changes while this action is selected. */
	UFUNCTION(BlueprintImplementableEvent, Category="Grid | Actions", DisplayName="Hovered Tile Changed")
	void BP_HoveredTileChanged(FIntPoint HoveredTile);

	/** Blueprint hook called when this action is executed on a tile. */
	UFUNCTION(BlueprintImplementableEvent, DisplayName="Execute", Category="Grid | Actions")
	void BP_Execute(const FIntPoint& Index);
	
	virtual void InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext);
	virtual void InternalDeselect();
	virtual void InternalHoveredTileChanged(const FIntPoint& InHoveredTile);
	virtual void InternalExecute(const FIntPoint& Index);
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly)
	bool bExecuteActionOnHover = false;


	/** Interaction component that owns this action. Set on Select, cleared on Deselect. */
	UPROPERTY(Transient, BlueprintReadWrite, Category="Grid | Actions | Context")
	TObjectPtr<UGridInteractionComponent> Owner;

	/** Interaction component that owns this action. Set on Select, cleared on Deselect. */
	UPROPERTY(Transient, BlueprintReadWrite, Category="Grid | Actions | Context")
	TObjectPtr<AGridInstance> Grid;
		
	/** Shared context of the current action interaction. */
	const FGridActionContext* Context = nullptr;
private:
	/** True between Select and Deselect. */
	bool bIsActive = false;

	/** True once Finish or Cancel has been called for the current selection. Prevents reporting twice. */
	bool bResultReported = false;


	
};
