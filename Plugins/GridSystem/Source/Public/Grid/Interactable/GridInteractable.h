// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Interface.h"
#include "GridInteractable.generated.h"

UINTERFACE()
class UGridInteractable : public UInterface
{
	GENERATED_BODY()
};


/**
 * Implemented by any actor that reacts to being hovered or selected through the grid
 * (battlers, props, interactive tiles...).
 *
 * Called by UGridInteractionComponent, which owns the hover and selection state.
 * The grid module only knows this interface, so the game module can plug its own
 * feedback (outline, sound, UI...) without the grid depending on it.
 *
 * Calls are made on state changes only: an actor receives true when it becomes hovered
 * (or selected) and false when it stops being so.
 */
class GRIDSYSTEM_API IGridInteractable
{
	GENERATED_BODY()

public:
	/**
	 * Called when this actor starts or stops being hovered by the grid interaction component.
	 * Hover and selection are independent: an actor can be both hovered and selected.
	 *
	 * @param bHovered True when the actor becomes hovered, false when it stops being hovered.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Grid | Interaction")
	void OnGridHoverChanged(const bool bHovered);

	/**
	 * Called when this actor is selected or deselected by the grid interaction component.
	 * Also called with false when another actor replaces it as the selected one.
	 *
	 * @param bSelected True when the actor becomes selected, false when it is deselected.
	 */
	UFUNCTION(BlueprintNativeEvent, Category = "Grid | Interaction")
	void OnGridSelectionChanged(const bool bSelected);
};
