// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/GridActionComposite.h"

void UGridActionComposite::InternalExecute(const FIntPoint& Index)
{
	if (!IsActive() || !Steps.IsValidIndex(CurrentStep) || !Steps[CurrentStep])
	{
		return;
	}

	LastExecutedTile = Index;
	Steps[CurrentStep]->Execute(Index);
}

void UGridActionComposite::InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext)
{
	Super::InternalSelect(InOwner, InGrid, InContext);
	StartStep(0);
}

void UGridActionComposite::InternalDeselect()
{
	StopCurrentStep();
	CurrentStep = INDEX_NONE;
	LastExecutedTile = FIntPoint::NoneValue;
	Super::InternalDeselect();
}

void UGridActionComposite::InternalHoveredTileChanged(const FIntPoint& InHoveredTile)
{
	Super::InternalHoveredTileChanged(InHoveredTile);

	if (Steps.IsValidIndex(CurrentStep) && Steps[CurrentStep])
	{
		Steps[CurrentStep]->HoveredTileChanged(InHoveredTile);
	}
}

void UGridActionComposite::InternalRestartSequence()
{
	ClearSelectedTiles();
	BP_RestartSequence();
	StartStep(0);
}

void UGridActionComposite::InternalStepFinished()
{
	const bool bStepIsComposite = Steps.IsValidIndex(CurrentStep) && Cast<UGridActionComposite>(Steps[CurrentStep]) != nullptr;

	StopCurrentStep();

	if (!bStepIsComposite && LastExecutedTile != FIntPoint::NoneValue)
	{
		AddSelectedTile(LastExecutedTile);
	}

	StartStep(CurrentStep + 1);
}

void UGridActionComposite::InternalStepCancelled()
{
	Cancel();
}

void UGridActionComposite::StartStep(const int32 Index)
{
	CurrentStep = Index;
	if (!Steps.IsValidIndex(Index) || !Steps[Index])
	{
		if (bLoop)
		{
			InternalRestartSequence();
		} else
		{
			Finish();
		}
		
		return;
	}
	
	UGridActionBase* Step = Steps[Index];
	if (!Step)
	{
		UE_LOG(LogTemp, Warning, TEXT("UGridActionComposite::InternalStepCancelled(): %s -> Steps[%d] is null, canceling."), *GetName(), Index);
		CurrentStep = INDEX_NONE;
		Cancel();
		return;
	}
	
	Step->OnGridActionCompleted.AddUObject(this, &UGridActionComposite::InternalStepFinished);
	Step->OnGridActionCanceled.AddUObject(this, &UGridActionComposite::InternalStepCancelled);
	Step->Select(Owner, Grid, Owner->GetActionContext());
}

void UGridActionComposite::StopCurrentStep()
{
	if (Steps.IsValidIndex(CurrentStep) && Steps[CurrentStep])
	{
		Steps[CurrentStep]->OnGridActionCompleted.RemoveAll(this);
		Steps[CurrentStep]->OnGridActionCanceled.RemoveAll(this);
		Steps[CurrentStep]->Deselect();
	}
}

