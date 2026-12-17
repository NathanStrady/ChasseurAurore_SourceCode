// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "CA_BattlerSelectionComponent.generated.h"

class UCA_BattleManager;
class UGridPathfindingDebugMenu;
class UCA_DebugBattlerMenu;
class UCA_DebugMenu;
class UGridActionBase;
struct FGridActionContext;
class UGridInteractionComponent;
class UCA_GameAbility;
class ACA_Battler;

DECLARE_LOG_CATEGORY_EXTERN(LogBattleController, Log, All);

/** Steps of the player input flow during a battler's turn. */
UENUM(BlueprintType)
enum class ECA_InputPhase : uint8
{
	/** Waiting for the player to pick a battler. */
	SelectBattler,
	/** Waiting for the play to move the selected battler */
	MoveBattler,
	/** Battler picked, waiting for an ability choice. */
	SelectAbility,
	/** Ability picked, waiting for grid target(s). */
	Targeting,
	/** Ability is running, input locked. */
	Executing,
	/** The battle is not in the player phase: no input is accepted. */
	Locked,
	/** The flow is suspended: another system (debug menu) drives the interaction component. All grid action results are ignored. */
	Debug
	
};


/**
 * Drives the player selection flow: battler -> ability -> targeting -> execution.
 * Owns the current selection and bridges the grid interaction component
 * with the ability system.
 */
UCLASS(ClassGroup=(Controller), meta=(BlueprintSpawnableComponent, DisplayName="Battler Selection Component"))
class CHASSEURAURORE_API UCA_BattlerSelectionComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	/**
	 * Returns the ability currently selected.
	 * Null outside of the SelectAbility / Targeting / Executing phases.
	*/
	UFUNCTION(BlueprintPure, Category="Battler Selection Component")
	UCA_GameAbility* GetSelectedAbility() const { return SelectedAbility; }
	
	/** Returns the current step of the input flow. */
	UFUNCTION(BlueprintPure, Category="Battler Selection Component")
	ECA_InputPhase GetPhase() const { return Phase; }
	
	/** Returns the current selected battler. */
	UFUNCTION(BlueprintPure, Category="Battler Selection Component")
	ACA_Battler* GetSelectedBattler() const { return SelectedBattler; }
	
	/**
	 * Selects a battler and moves to the ability selection phase.
	 * @param NewBattler Battler to control.
	 */
	UFUNCTION(BlueprintCallable, Category="Battler Selection Component")
	void SelectBattler(ACA_Battler* NewBattler);
	
	/**
	 * Selects an ability for the current battler and starts targeting.
	 * @param AbilityClass Ability to use.
	 */
	UFUNCTION(BlueprintCallable, Category="Battler Selection Component")
	void SelectAbility(TSubclassOf<UCA_GameAbility> AbilityClass);
	
	/**
	 * While true, the component ignores grid action results so another system (debug menu) can drive the interaction component.
	 * Entering aborts the current flow, leaving re-arms the battler selection.
	 */
	UFUNCTION(BlueprintCallable, Category="Battler Selection Component")
	void SetDebugMode(bool bEnabled);

	UFUNCTION(BlueprintPure, Category="Battler Selection Component")
	bool IsInDebugMode() const { return Phase == ECA_InputPhase::Debug; }
	
	/** Steps back in the flow: cancels targeting and releases the pending ability. */
	UFUNCTION(BlueprintCallable, Category="Battler Selection Component")
	void Cancel();
	
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;
	
	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnSelectedBattlerChanged, ACA_Battler* /*OldBattler*/, ACA_Battler* /*NewBattler*/);
	/** Broadcast when the selected battler changes. */
	FOnSelectedBattlerChanged OnSelectedBattlerChanged;
	
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnInputPhaseChanged, ECA_InputPhase /*NewPhase*/);
	/** Broadcast on every phase transition. */
	FOnInputPhaseChanged OnInputPhaseChanged;
	
protected:
	UPROPERTY(EditDefaultsOnly, Instanced, Category="Battler Selection Component | Select Battler Action")
	TObjectPtr<UGridActionBase> BattlerSelectionComponent_SelectBattlerAction;
	
	UPROPERTY(EditDefaultsOnly, Category="Battle")
	TSubclassOf<UCA_GameAbility> MoveAbilityClass;
private:
	/** Selects the "select battler" grid action on the interaction component, so the next confirm picks a battler. */
	void ArmSelectBattlerAction() const;
	
	/** Cleans up the ability that was selected but not executed. */
	void ReleasePendingAbility();
	
	ACA_Battler* DetachSelectedBattler();

	/**
	 * Grid interaction callback: the grid action finished, Ctx holds the result.
	 * The behavior depends on the current phase:
	 * - SelectBattler: Ctx.SelectedActor is the battler to select.
	 * - Targeting: Ctx holds the chosen target(s) for the selected ability.
	 * Any other phase is ignored.
	 *
	 * @param Ctx The context returned by the grid action.
	 */
	void InternalActionCompleted(const FGridActionContext& Ctx);

	/**
	 * Grid interaction callback: the grid action was canceled.
	 * The behavior depends on the current phase:
	 * - SelectBattler: the battler selection was canceled, nothing is selected.
	 * - Targeting: the targeting was canceled, the pending ability is released and we go back to ability selection.
	 * Any other phase is ignored.
	 */
	void InternalActionCanceled();

	/**
	 * Ability callback: the executing ability has ended.
	 * 
	 * @param Ability The ability that has ended.
	 */
	void InternalAbilityEnded(UCA_GameAbility* Ability);

	/** Activates the selected ability using the targeting result. */
	void InternalActivate();

	/** Changes the phase and broadcasts OnInputPhaseChanged.
	 * 
	 * @param NewPhase The new phase to change.
	 */
	void SetPhase(ECA_InputPhase NewPhase);
	
	UPROPERTY(Transient)
	TObjectPtr<UCA_BattleManager> BattleManager;

	/** Current step of the input flow (read-only, shown for debugging). */
	UPROPERTY(Transient, VisibleAnywhere)
	ECA_InputPhase Phase = ECA_InputPhase::SelectBattler;

	/** Grid interaction component used for targeting. */
	UPROPERTY(Transient)
	TObjectPtr<UGridInteractionComponent> Interaction;

	/** Battler currently controlled by the player. */
	UPROPERTY(Transient)
	TObjectPtr<ACA_Battler> SelectedBattler;

	/** Ability instance pending or running for the selected battler. */
	UPROPERTY(Transient)
	TObjectPtr<UCA_GameAbility> SelectedAbility;

	UPROPERTY(Transient)
	TObjectPtr<UGridPathfindingDebugMenu> GridDebugMenu;
	
	/** Re-entrancy guard while an action is being processed. */
	bool bBusy = false;
	
	FDelegateHandle ActionCompletedHandle;
	FDelegateHandle ActionCanceledHandle;
};
