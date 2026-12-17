// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BaseGameAbility.h"
#include "Actions/GridActionBase.h"
#include "Actions/GridInteractionComponent.h"
#include "CA_GridAbility.generated.h"


class UCA_GridCommandBattle;
class UGridActionBase;

UCLASS(Abstract)
class CHASSEURAURORE_API UCA_GridAbility : public UCA_BaseGameAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category="Ability | Grid Abilities")
	bool NeedsTargeting() const { return TargetingAction != nullptr; }
	
	UFUNCTION(BlueprintPure, Category = "Ability | Action")
	UGridActionBase* GetTargetingAction() const { return TargetingAction; }

	/** Validates the picked context and stores it if valid. */
	UFUNCTION(BlueprintCallable, Category = "Ability | Target")
	bool SetTargets(const FGridActionContext& Ctx);
	
	void SetTargetingAction(TSubclassOf<UGridActionBase> TargetingActionClass);
	
	/**
	 * Single entry point to start a targeting: creates the action if needed, builds the context
	 * from the controller's current one (picked tiles cleared, origin = battler tile)
	 * and lets ConfigureTargeting fill both.
	 * Call it again to retry after rejected targets.
	 *
	 * @param InBase Current context of the controller (interaction component).
	 * @param OutAction The action modified.
	 * @param OutContext The context modified.
	 * @return False if the ability has no targeting action.
	 */
	bool BeginTargeting(const FGridActionContext& InBase, UGridActionBase*& OutAction, FGridActionContext& OutContext);
protected:
	UFUNCTION(BlueprintNativeEvent, Category = "Ability | Target", meta = (DisplayName = "Configure Targeting"))
	void ConfigureTargeting(UGridActionBase* Action, UPARAM(ref) FGridActionContext& Ctx);
	
	UFUNCTION(BlueprintCallable, Category="Ability | Command")
	bool CreateCommandInstance(UObject* Outer, ACA_Battler* Battler, UCA_GridCommandBattle*& OutCommand) const;
	
	UFUNCTION(BlueprintNativeEvent, Category="Ability | Context", meta=(DisplayName="Validate Context"))
	bool ValidateContext(const FGridActionContext& Ctx);
	
	UPROPERTY(EditDefaultsOnly, Category="Command")
	TSubclassOf<UCA_GridCommandBattle> GridCommandClass;
	
	UPROPERTY(Transient, BlueprintReadOnly, Category="Ability | Context")
	FGridActionContext Context;

	UPROPERTY(Transient)
	TObjectPtr<UGridActionBase> TargetingAction;
	
	UPROPERTY(Transient)
	TObjectPtr<UCA_GridCommandBattle> GridCommand; 
	
private:
	UPROPERTY(Transient)
	bool bTargetsValid = false;
};
