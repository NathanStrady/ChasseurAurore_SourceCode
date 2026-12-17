// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Abilities/CA_GridAbility.h"
#include "CA_BattleSystem/CA_Command/CA_GridCommandBattle.h"


bool UCA_GridAbility::SetTargets(const FGridActionContext& Ctx)
{
	Context = Ctx;
	bTargetsValid = ValidateContext(Ctx);
	return bTargetsValid;
}

void UCA_GridAbility::SetTargetingAction(const TSubclassOf<UGridActionBase> TargetingActionClass)
{
	if (!TargetingActionClass)
	{
		return;
	}
	TargetingAction = NewObject<UGridActionBase>(this, TargetingActionClass);
}

bool UCA_GridAbility::BeginTargeting(const FGridActionContext& InBase, UGridActionBase*& OutAction,
                                     FGridActionContext& OutContext)
{
	OutAction = nullptr;
	if (!TargetingAction)
	{
		return false;
	}
	
	// Start from the controller context, then apply what belongs to this ability.
	FGridActionContext Ctx = InBase;
	Ctx.SelectedTiles.Reset();
	Ctx.OriginTile = GetBattlerTile();

	ConfigureTargeting(TargetingAction, Ctx);

	bTargetsValid = false;
	OutAction = TargetingAction;
	OutContext = Ctx;
	return true;
}

void UCA_GridAbility::ConfigureTargeting_Implementation(UGridActionBase* Action, FGridActionContext& Ctx){ }


bool UCA_GridAbility::CreateCommandInstance(UObject* Outer, ACA_Battler* Battler, UCA_GridCommandBattle*& OutCommand) const
{
	if (!GridCommandClass || !Outer)
	{
		OutCommand = nullptr;
		return false;
	}
	
	OutCommand = NewObject<UCA_GridCommandBattle>(Outer, GridCommandClass);
	if (!OutCommand)
	{
		return false;
	}
	
	OutCommand->SetBattleContext(GetBattle(), Battler);
	return true;
}

bool UCA_GridAbility::ValidateContext_Implementation(const FGridActionContext& Ctx)
{
	ensureMsgf(false, TEXT("UCA_GridAbility::ValidateContext(): Not implemented"));
	return true;
}






