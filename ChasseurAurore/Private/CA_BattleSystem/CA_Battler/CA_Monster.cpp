// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Battler/CA_Monster.h"

#include "CA_BattleSystem/CA_AISystem/CA_AIBrain.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"
#include "CA_Ui/CA_ViewModels/CA_MonsterVM.h"
#include "Components/WidgetComponent.h"
#include "View/MVVMView.h"

class UMVVMView;
// Sets default values
ACA_Monster::ACA_Monster()
{
	TurnWidgetComponent = CreateDefaultSubobject<UWidgetComponent>("TurnWidgetComponent");
	TurnWidgetComponent->SetupAttachment(RootComponent);
	TurnWidgetComponent->SetWidgetSpace(EWidgetSpace::World);
	
	AIBrain = CreateDefaultSubobject<UCA_AIBrain>("AIBrain");
}

/**
 * Add or substract how much turn there is left before the monster will act
 * @param NewValue The value to add or substract
 */
void ACA_Monster::AddOrSubstractTurn(int NewValue)
{
	SetCountdown(CurrentTurnBeforeAction + NewValue);
}

/**
 * Set the turn count
 * @param NewValue New turn count
 */
void ACA_Monster::SetCurrentTurnBeforeAction(int32 NewValue)
{
	CurrentTurnBeforeAction = NewValue;
}

void ACA_Monster::StartAITurn()
{
	UCA_Battle* Battle = BoundBattle.Get();
	if (!Battle || !IsValid(AIBrain))
	{
		OnMonsterTurnFinished.Broadcast(this);
		return;
	}
	
	Context = AIBrain->BuildContext(Battle->GetContext());
	AIBrain->BeginTurn(Context);
}

/**
 * Bind to the current battle to subscribe
 * @param Battle Current battle
 */
void ACA_Monster::BindToBattle(UCA_Battle* Battle)
{
	BoundBattle = Battle;
}

void ACA_Monster::UnbindFromBattle()
{
	BoundBattle.Reset();
}

// Called when the game starts or when spawned
void ACA_Monster::BeginPlay()
{
	Super::BeginPlay();
	
	//CurrentTurnBeforeAction = BaseTurnBeforeAction;
	TurnVM = NewObject<UCA_MonsterVM>();
	TurnVM->SetTurnBeforeAction(CurrentTurnBeforeAction);
	
	TurnWidgetComponent->InitWidget();
	if (UUserWidget* Widget = TurnWidgetComponent->GetUserWidgetObject())
	{
		if (UMVVMView* View = Widget->GetExtension<UMVVMView>())
		{
			View->SetViewModelByClass(TurnVM);
		}
	}
	
	if (IsValid(AIBrain))
	{
		AIBrain->OnTurnFinished.AddUObject(this, &ACA_Monster::HandleAITurnFinished);
	}
}

void ACA_Monster::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(AIBrain)) { AIBrain->ClearTelegraph(); }
	UnbindFromBattle();
	Super::EndPlay(EndPlayReason);
}

void ACA_Monster::PlanNextAttack() const
{
	if (UCA_Battle* Battle = BoundBattle.Get())
	{
		AIBrain->PlanTelegraph(AIBrain->BuildContext(Battle->GetContext()));
	}
}

void ACA_Monster::SetCountdown(int32 NewValue)
{
	CurrentTurnBeforeAction = FMath::Max(0, NewValue);
	if (TurnVM)
	{
		TurnVM->SetTurnBeforeAction(CurrentTurnBeforeAction);
	}
	
	if (!IsValid(AIBrain))
	{
		return;
	}
	
	if (CurrentTurnBeforeAction == 1)
	{
		if (!AIBrain->HasTelegraph())
		{
			PlanNextAttack();
		}
	}
	else if (CurrentTurnBeforeAction > 1)
	{
		AIBrain->ClearTelegraph();
	}
}

void ACA_Monster::HandleAITurnFinished()
{
	AIBrain->ClearTelegraph();
	SetCountdown(BaseTurnBeforeAction);
	OnMonsterTurnFinished.Broadcast(this);
}


