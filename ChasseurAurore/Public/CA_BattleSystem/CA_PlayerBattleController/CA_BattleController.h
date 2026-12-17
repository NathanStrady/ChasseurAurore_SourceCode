// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "InputActionValue.h"
#include "CA_BattleSystem/CA_RunCamera.h"
#include "CA_Manager/CA_Controller/CA_MasterController.h"
#include "CA_BattleController.generated.h"

class UCA_BaseInputComponent;
class ACA_Battler;
class UCA_BattlerSelectionComponent;

/**
 * Player controller used during battles.
 * Routes confirm/cancel input to the grid interaction and battler selection components,
 * and keeps the grid informed of which battler is currently selected.
 */
UCLASS()
class CHASSEURAURORE_API ACA_BattleController : public ACA_MasterController
{
	GENERATED_BODY()
	
public:
	ACA_BattleController(const FObjectInitializer& Initializer);

	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	UFUNCTION(BlueprintCallable)
	UCA_BattlerSelectionComponent* GetBattlerSelectionComponent() const { return BattlerSelectionComponent; }
	
	ACA_RunCamera* GetRunCamera() const;
protected:

	
	/** Confirm input pressed: triggers the grid action and enables hover execution. */
	void Input_GridAction_DoGridAction_Pressed();
	
	/** Confirm input released: disables hover execution. */
	void Input_GridAction_DoGridAction_Released();
	
	void Input_GridAction_CancelAction_Pressed();
	
	/** Cancel input: steps back in the battler selection flow. */
	void Input_BattlerSelection_Cancel_Pressed();
	
	void Input_CameraMovement_Pressed(const FInputActionValue& Value);
	void Input_CameraMovement_Released();
	
	/** Binds the battle input actions (grid confirm / cancel) on top of the base controller bindings. 
	 * 
	 * @param Input Current input component to which the action should be bound.
	 */
	virtual void InitializePlayerInput(UCA_BaseInputComponent* Input) override;
	
	/** Subscribes to selection changes from BattlerSelectionComponent. */
	virtual void BeginPlay() override;
	
	/** Mapping context added to the local player while this controller is active. Must be set in the BP defaults. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Input")
	TObjectPtr<const UInputMappingContext> BattleMappingContext;

	/** Priority of the battle mapping context. Higher than the base context so battle inputs win on conflicts. */
	UPROPERTY(EditDefaultsOnly, Category = "Input")
	int32 BattleMappingPriority = 1;
	
	/** Handles which battler is selected and the selection steps (including cancel). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "BattlerSelectionComponent")
	TObjectPtr<UCA_BattlerSelectionComponent> BattlerSelectionComponent;
	
	/** Handles interaction with the grid (actions, hover execution, selected battler). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, DisplayName="Grid Interaction");
	TObjectPtr<UGridInteractionComponent> GridInteractionComponent;
	
	/** Input config (actions <-> gameplay tags) used for the battle bindings. Must be set in the BP defaults. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Input")
	UCA_BaseInputConfig* BattleInputData;
	

private:
	/** Forwards the newly selected battler to the grid interaction component. */
	UFUNCTION()
	void InternalSelectedBattlerChanged(ACA_Battler* Old, ACA_Battler* New);
};
