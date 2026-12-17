// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattlerSelectionComponent.h"
#include "CA_BattleSystem/CA_Abilities/CA_GridAbility.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "CA_BattleSystem/CA_Battler/CA_BattlerTags.h"
#include "Runtime/Engine/Classes/Engine/World.h"

DEFINE_LOG_CATEGORY(LogBattleController);

void UCA_BattlerSelectionComponent::SelectBattler(ACA_Battler* NewBattler)
{
	if (Phase == ECA_InputPhase::Debug)
	{
		return;
	}
	
	// Release the current ability, unbind and deselect the old battler.
	ACA_Battler* const Old = DetachSelectedBattler();

	// Set the new selected battler and bind the new event.
	SelectedBattler = NewBattler;
	if (NewBattler)
	{
		NewBattler->GetAbilitySystemComponent()->OnAnyAbilityEnded.AddUObject(this, &UCA_BattlerSelectionComponent::InternalAbilityEnded);
		NewBattler->SetSelected(true);
	}
	
	// Broadcast the change to the UI.
	OnSelectedBattlerChanged.Broadcast(Old, NewBattler);

	// Set the new phase to the select ability. If the new battler is null, we're looping back to the battler selection.
	SetPhase(NewBattler ? ECA_InputPhase::SelectAbility : ECA_InputPhase::SelectBattler);
	if (!NewBattler)
	{
		ArmSelectBattlerAction();
		return;
	}
	SelectAbility(MoveAbilityClass);
}

void UCA_BattlerSelectionComponent::SelectAbility(const TSubclassOf<UCA_GameAbility> AbilityClass)
{
	if (!AbilityClass || !SelectedBattler || !Interaction)
	{
		return;
	}
	
	if (Phase == ECA_InputPhase::MoveBattler || Phase == ECA_InputPhase::Targeting)
	{
		Interaction->CancelSelectedAction();
	}
	
	UCA_GameAbility* const Ability = SelectedBattler->GetAbilitySystemComponent()->FindAbility(AbilityClass);
	if (!Ability)
	{
		return;
	}

	SelectedAbility = Ability;
	UCA_GridAbility* const G = Cast<UCA_GridAbility>(Ability);
	if (!G || !G->NeedsTargeting())
	{
		InternalActivate();
		return;
	}

	UGridActionBase* Action = nullptr;
	FGridActionContext Ctx;
	if (!G->BeginTargeting(Interaction->GetActionContext(), Action, Ctx))
	{
		ReleasePendingAbility();
		return;
	}


	const bool bIsMove = MoveAbilityClass && Ability->IsA(MoveAbilityClass);
	Interaction->SetSelectedAction(Action, Ctx);
	SetPhase(bIsMove ? ECA_InputPhase::MoveBattler : ECA_InputPhase::Targeting);
}

void UCA_BattlerSelectionComponent::SetDebugMode(bool bEnabled)
{
	if (bEnabled == (Phase == ECA_InputPhase::Debug))
	{
		return;
	}

	if (!ensureMsgf(Interaction, TEXT("%s::SetDebugMode(): Interaction is invalid."), *GetNameSafe(this)))
	{
		return;
	}

	if (bEnabled)
	{
		// Don't cut an ability that is running.
		if (Phase == ECA_InputPhase::Executing)
		{
			return;
		}

		// Switch the phase first: every callback fired by what follows is ignored.
		SetPhase(ECA_InputPhase::Debug);

		// Abort the flow: release the ability, deselect the battler.
		if (ACA_Battler* const Old = DetachSelectedBattler())
		{
			OnSelectedBattlerChanged.Broadcast(Old, nullptr);
		}

		// Drop the armed action (select battler / targeting): the debug button sets its own afterwards,
		// and a click on the grid must not pick a battler in the meantime.
		Interaction->SetSelectedAction(nullptr);
	}
	else
	{
		// Still in the Debug phase: dropping the debug action fires callbacks that are ignored.
		Interaction->SetSelectedAction(nullptr);

		SetPhase(ECA_InputPhase::SelectBattler);
		ArmSelectBattlerAction();
	}
}

void UCA_BattlerSelectionComponent::Cancel()
{
	UCA_Battle* const Battle = BattleManager ? BattleManager->GetCurrentBattle() : nullptr;
	switch (Phase)
	{
		case ECA_InputPhase::SelectBattler:
			break;
		
		case ECA_InputPhase::MoveBattler:
			SelectBattler(nullptr);
			break;
		case ECA_InputPhase::SelectAbility:
			{
				if (Battle && Battle->CancelBattlerMove(SelectedBattler))
				{
					SelectAbility(MoveAbilityClass);
					break;
				}

				SelectBattler(nullptr);
				break;
			}
		case ECA_InputPhase::Targeting:
			Interaction->CancelSelectedAction();
			break;
		
		case ECA_InputPhase::Debug:
			Interaction->CancelSelectedAction();
			break;
		default: 
			break;
	}
}

void UCA_BattlerSelectionComponent::BeginPlay()
{
	Super::BeginPlay();
	Interaction = GetOwner()->FindComponentByClass<UGridInteractionComponent>();
	if (!ensureMsgf(Interaction, TEXT("%s::BeginPlay(): No UGridInteractionComponent found on owner %s."),
	   *GetNameSafe(this),
	   *GetNameSafe(GetOwner())))
	{
		return;
	}

	ActionCompletedHandle = Interaction->OnActionCompleted.AddUObject(this, &UCA_BattlerSelectionComponent::InternalActionCompleted);
	ActionCanceledHandle = Interaction->OnActionCanceled.AddUObject(this, &UCA_BattlerSelectionComponent::InternalActionCanceled);

	ArmSelectBattlerAction();
	if (!ensureMsgf(BattlerSelectionComponent_SelectBattlerAction, TEXT("%s::BeginPlay(): Select Battler Action is invalid."),
	   *GetNameSafe(this)))
	{
		return;
	}

	Interaction->SetSelectedAction(BattlerSelectionComponent_SelectBattlerAction);
	
	UCA_BattleManager* Manager = GetWorld()->GetSubsystem<UCA_BattleManager>();
	if (!ensureMsgf(Manager, TEXT("%s::BeginPlay(): BattleManager is invalid."), *GetNameSafe(this)))
	{
		return;
	}
	
	BattleManager = Manager;
}

void UCA_BattlerSelectionComponent::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (Interaction)
	{
		Interaction->OnActionCompleted.Remove(ActionCompletedHandle);
		Interaction->OnActionCanceled.Remove(ActionCanceledHandle);
	}

	ActionCompletedHandle.Reset();
	ActionCanceledHandle.Reset();
	Interaction = nullptr;
	BattleManager = nullptr;

	Super::EndPlay(EndPlayReason);
}

void UCA_BattlerSelectionComponent::ArmSelectBattlerAction() const
{
	if (Phase == ECA_InputPhase::Debug)
	{
		return;
	}
	
	
	if (!ensureMsgf(Interaction, TEXT("%s::ArmSelectBattlerAction(): Interaction is invalid."), *GetNameSafe(this)))
	{
		return;
	}

	if (!ensureMsgf(BattlerSelectionComponent_SelectBattlerAction, TEXT("%s::ArmSelectBattlerAction(): Select Battler Action is invalid."), *GetNameSafe(this)))
	{
		return;
	}

	UE_LOG(LogBattleController, Verbose, TEXT("%s::ArmSelectBattlerAction(): Select battler action armed."), *GetNameSafe(this));
	Interaction->SetSelectedAction(BattlerSelectionComponent_SelectBattlerAction);
}

void UCA_BattlerSelectionComponent::ReleasePendingAbility()
{
	SelectedAbility = nullptr;
}

ACA_Battler* UCA_BattlerSelectionComponent::DetachSelectedBattler()
{
	ReleasePendingAbility();

	ACA_Battler* const Old = SelectedBattler;
	if (Old)
	{
		Old->GetAbilitySystemComponent()->OnAnyAbilityEnded.RemoveAll(this);
		Old->SetSelected(false);
	}

	SelectedBattler = nullptr;
	return Old;
}


void UCA_BattlerSelectionComponent::InternalActionCompleted(const FGridActionContext& Ctx)
{
    switch (Phase)
    {
    case ECA_InputPhase::SelectBattler:
    {
       // The grid action was used to pick a battler on the field.
       ACA_Battler* const Battler = Cast<ACA_Battler>(Ctx.SelectedActor);
    	if (!Battler)
    	{
    		UE_LOG(LogBattleController, Verbose, TEXT("%s::InternalActionCompleted(): Selected actor (%s) is not an ACA_Battler, waiting for a new pick."),
			   *GetNameSafe(this),
			   *GetNameSafe(Ctx.SelectedActor));
    		ArmSelectBattlerAction();
    		return;
    	}
    	
	    // Only survivors can be controlled by the player.
	    if (!Battler->GetBattlerType().MatchesTag(CA_BattlerTags::Battler_Type_Survivor))
	    {
    		UE_LOG(LogBattleController, Log, TEXT("%s::InternalActionCompleted(): Battler %s ignored, its type (%s) is not a Survivor."),
			   *GetNameSafe(this),
			   *GetNameSafe(Battler),
			   *Battler->GetBattlerType().ToString());
	    	ArmSelectBattlerAction();
    		return;
	    }
		
    	// Only survivors that didn't act this turn.
    	if (!BattleManager->GetCurrentBattle()->CanBattlerAct(Battler))
    	{
    		UE_LOG(LogBattleController, Log, TEXT("%s::InternalActionCompleted(): Battler %s ignored, he has already acted this turn."),
			   *GetNameSafe(this),
			   *GetNameSafe(Battler));
    		ArmSelectBattlerAction();
    		return;
    	}
    	
       UE_LOG(LogBattleController, Log, TEXT("%s::InternalActionCompleted(): Battler %s selected."),
          *GetNameSafe(this),
          *GetNameSafe(Battler));

       SelectBattler(Battler);
       break;
    }
	
    case ECA_InputPhase::MoveBattler:
    case ECA_InputPhase::Targeting:
    {
       // The grid action was used to pick a target for the selected ability.
       UCA_GridAbility* const G = Cast<UCA_GridAbility>(SelectedAbility);
       if (!G)
       {
          UE_LOG(LogBattleController, Error, TEXT("%s::InternalActionCompleted(): SelectedAbility (%s) is not a UCA_GridAbility."),
             *GetNameSafe(this),
             *GetNameSafe(SelectedAbility));
          return;
       }

       // If the targets are valid, we can activate the ability, otherwise we ask for another target.
       if (G->SetTargets(Ctx))
       {
          UE_LOG(LogBattleController, Log, TEXT("%s::InternalActionCompleted(): Targets accepted for ability %s, activating."),
             *GetNameSafe(this),
             *GetNameSafe(G));
          InternalActivate();
       }
       else
       {
          UE_LOG(LogBattleController, Log, TEXT("%s::InternalActionCompleted(): Targets rejected for ability %s, asking for another target."),
             *GetNameSafe(this),
             *GetNameSafe(G));
       		UGridActionBase* Action = nullptr;
       		FGridActionContext NewCtx;
       		if (G->BeginTargeting(Ctx, Action, NewCtx))
       		{
       			Interaction->SetSelectedAction(Action, NewCtx);
       		}
       }
       break;
    }

    case ECA_InputPhase::Debug:
       // A debug action finished, it is not ours to handle.
       break;

    default:
       UE_LOG(LogBattleController, Verbose, TEXT("%s::InternalActionCompleted(): Ignored, current phase is %s (expected SelectBattler or Targeting)."),
          *GetNameSafe(this),
          *UEnum::GetValueAsString(Phase));
    	
    	ensureMsgf(false, TEXT("%s::InternalActionCompleted(): Ignored, current phase is %s (expected SelectBattler or Targeting)."),
		  *GetNameSafe(this),
		  *UEnum::GetValueAsString(Phase));
       break;
    }
}

void UCA_BattlerSelectionComponent::InternalActionCanceled()
{
	switch (Phase)
	{
	case ECA_InputPhase::SelectBattler:
		{
			// The grid action was canceled while picking a battler: nothing to clean up.
			UE_LOG(LogBattleController, Log, TEXT("%s::InternalActionCanceled(): Battler selection was cancelled."),
			   *GetNameSafe(this));
			ArmSelectBattlerAction();
			break;
		}

	case ECA_InputPhase::MoveBattler:
	case ECA_InputPhase::Targeting:
		{
			UE_LOG(LogBattleController, Log, TEXT("%s::InternalActionCanceled(): Targeting cancelled for ability %s, back to ability selection."),
			   *GetNameSafe(this),
			   *GetNameSafe(SelectedAbility));

			// We are releasing the current pending ability and set back the phase to the selection one.
			ReleasePendingAbility();
			SetPhase(ECA_InputPhase::SelectAbility);
			break;
		}

	case ECA_InputPhase::Debug:
		// A debug action was canceled, it is not ours to handle.
		break;

	default:
		UE_LOG(LogBattleController, Verbose, TEXT("%s::InternalActionCanceled(): Ignored, current phase is %s (expected SelectBattler or Targeting)."),
		   *GetNameSafe(this),
		   *UEnum::GetValueAsString(Phase));
		ensureMsgf(false, TEXT("%s::InternalActionCanceled(): Unexpected phase %s (expected SelectBattler or Targeting)."),
		   *GetNameSafe(this),
		   *UEnum::GetValueAsString(Phase));
		break;
	}
}

void UCA_BattlerSelectionComponent::InternalAbilityEnded(UCA_GameAbility* Ability)
{
	if (Ability != SelectedAbility) 
		return;
	
	const UCA_BaseGameAbility* const BaseAbility = Cast<UCA_BaseGameAbility>(Ability);
	if (!BaseAbility)
	{
		return;
	}
	
	ReleasePendingAbility();
	UCA_Battle* Battle = BattleManager ? BattleManager->GetCurrentBattle() : nullptr;
	if (!Battle)
	{
		return;
	}
	
	if (BaseAbility->IsConsumingActions())
	{
		Battle->EndBattlerTurn(SelectedBattler);
		SelectBattler(nullptr);
		return;
	}
	
	SetPhase(ECA_InputPhase::SelectAbility);
}

void UCA_BattlerSelectionComponent::InternalActivate()
{
	if (Phase == ECA_InputPhase::Executing)
	{
		return;
	}
	
	SetPhase(ECA_InputPhase::Executing);
	
	// We are activating the selected ability, if it has failed, we're safeguarding by ask for a new ability to be selected.
	if (!SelectedBattler->GetAbilitySystemComponent()->TryActivateAbility(SelectedAbility->GetClass()))
	{
		SelectedAbility = nullptr;        
		SetPhase(ECA_InputPhase::SelectAbility);
	}
}

void UCA_BattlerSelectionComponent::SetPhase(const ECA_InputPhase NewPhase)
{
	if (Phase == NewPhase) return;
	
	UE_LOG(LogBattleController, Log, TEXT("%s::SetPhase(): Phase changed from %s to %s."),
		*GetNameSafe(this),
		*UEnum::GetValueAsString(Phase),
		*UEnum::GetValueAsString(NewPhase));
	
	Phase = NewPhase;
	OnInputPhaseChanged.Broadcast(NewPhase);
}
