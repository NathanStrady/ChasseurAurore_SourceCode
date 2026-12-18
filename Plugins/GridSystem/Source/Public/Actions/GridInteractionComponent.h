// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "Utils/GridUtilities.h"
#include "GridInteractionComponent.generated.h"


class UGridUtilities;
struct FGridActionContext;
class UGridActionBase;
class UGridAction_Base;
class AGridInstance;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnSelectedActionChangedSignature, const UGridActionBase*, Action);
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnHoveredTileChangedSignature);

USTRUCT(BlueprintType)
struct GRIDSYSTEM_API FGridActionContext
{
	GENERATED_BODY()

	friend class UGridActionComposite;
	
	/** Tiles selected during the current interaction. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | Actions")
	TArray<FIntPoint> SelectedTiles;
	
	UPROPERTY(BlueprintReadOnly, Category="Grid | Actions")
	TArray<FIntPoint> SelectedPath;

	/** Currently hovered tile. */
	UPROPERTY(BlueprintReadOnly, Category="Grid | Actions")
	FIntPoint HoveredTile = FIntPoint::NoneValue;
	
	UPROPERTY(BlueprintReadOnly, Category="Grid | Actions")
	AActor* HoveredActor = nullptr;
	
	UPROPERTY(BlueprintReadOnly, Category="Grid | Actions")
	AActor* SelectedActor = nullptr;
	
	/** Tile when the action is starting from (Example: Tile of the actor that starting it). */
	UPROPERTY(BlueprintReadWrite, Category="Grid | Actions")
	FIntPoint OriginTile = FIntPoint::NoneValue;

	/** Max path cost for actions with range */
	UPROPERTY(BlueprintReadWrite, Category="Grid | Actions")
	int32 MaxPathCost = 2;
};

DECLARE_MULTICAST_DELEGATE_OneParam(FOnActionCompletedSignature, const FGridActionContext&);
DECLARE_MULTICAST_DELEGATE(FOnActionCanceledSignature);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class GRIDSYSTEM_API UGridInteractionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UGridInteractionComponent();
	
	// Called when the game starts
	virtual void BeginPlay() override;
	
	UFUNCTION(BlueprintPure, Category="Grid | Interaction")
	AActor* GetActorUnderCursor() const;
	
	/** Set the tile under the cursor as hovered. */
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction", meta=(ToolTip="Change the tile state to hovered when the cursor is hovering the said tile."))
	void UpdateTileUnderCursor();
	
	/** Execute the current selected action. */
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction", DisplayName="Do Grid Action",  meta=(ToolTip="Execute the current selected action."))
	void DoGridAction();
	
	/** Returns the current selected action. */
	UFUNCTION(BlueprintPure, Category="Grid | Interaction", meta=(ToolTip="Returns the current selected action."))
	const UGridActionBase* GetSelectedAction() const { return SelectedAction; }
	
	UFUNCTION(BlueprintPure, Category="Grid | Interaction")
	FGridActionContext GetActionContext() const { return ActionContext; } 
	
	/**
	 * Instantiate the given action and set it as the currently selected one.
	 * Replaces the previously selected action, if any.
	 *
	 * @param Action Instance of the action to instantiate and select.
	 * @param Seed 
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction")
	void SetSelectedAction(UGridActionBase* Action, const FGridActionContext& Seed = FGridActionContext());
	
	UFUNCTION(BlueprintCallable)
	void SetSelectedPath(const TArray<FIntPoint>& Path);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	void SetHoveredTile(const FIntPoint& Tile);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	void AddSelectedTile(const FIntPoint& Tile);

	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	void RemoveSelectedTile(const FIntPoint& Tile);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	bool RemoveLastSelectedTile(const FIntPoint& Tile);

	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	void ClearSelectedTiles();

	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	void SetOriginTile(const FIntPoint& NewOriginTile);

	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	void SetMaxPathCost(int32 NewMaxPathCost);

	UFUNCTION(BlueprintCallable, Category="Grid | Interaction")
	void SetSelectedActor(AActor* NewSelectedActor);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction")
	void SetHoveredActor(AActor* NewHoveredActor);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction")
	void SetHoverExecution(bool bInIsHoverExecutionInputDown);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction | Context")
	void ReplaceActionContext(const FGridActionContext& NewContext);
	
	UFUNCTION(BlueprintCallable, Category="Grid | Interaction")
	void CancelSelectedAction();
	
	UPROPERTY(BlueprintAssignable)
	FOnSelectedActionChangedSignature OnSelectedActionChanged;
	
	UPROPERTY(BlueprintAssignable)
	FOnHoveredTileChangedSignature OnHoveredTileChanged;
	
	FOnActionCompletedSignature OnActionCompleted;
	FOnActionCanceledSignature OnActionCanceled;
protected:
	UPROPERTY(Transient, VisibleInstanceOnly, BlueprintReadOnly, DisplayName="Grid", Category="Grid | Interaction")
	TObjectPtr<AGridInstance> Grid; 
	
	UPROPERTY(Transient, BlueprintReadOnly, Category="Grid | Interaction")
	FGridActionContext ActionContext;
	
	UPROPERTY(Transient, BlueprintReadWrite, Category="Grid | Interaction")
	bool bIsHoverExecutionInputDown = false;
	
	UPROPERTY(Transient, VisibleInstanceOnly, BlueprintReadOnly, DisplayName="Selected Action", Category="Grid | Interaction")
	TObjectPtr<UGridActionBase> SelectedAction; 
	
	UPROPERTY(Transient, BlueprintReadOnly)
	TObjectPtr<APlayerController> OwningController;

private:
	TWeakObjectPtr<AActor> HoveredActor;
	TWeakObjectPtr<AActor> SelectedActor;
	FIntPoint LastExecutedTile = FIntPoint::NoneValue;
	
	void DeselectCurrentAction();
	void InternalSelectedActionCompleted();
	void InternalSelectedActionCancelled();
};
