// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GridActionBase.h"
#include "GridActionComposite.generated.h"


UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced, DisplayName="Grid Action Sequence")
class GRIDSYSTEM_API UGridActionComposite : public UGridActionBase
{
	GENERATED_BODY()

protected:
	UFUNCTION(BlueprintImplementableEvent, DisplayName="Restart Sequence")
	void BP_RestartSequence();
	
	virtual void InternalExecute(const FIntPoint& Index) override;
	virtual void InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext) override;
	virtual void InternalDeselect() override;
	virtual void InternalHoveredTileChanged(const FIntPoint& InHoveredTile) override;
	void InternalRestartSequence();
	void InternalStepFinished();
	void InternalStepCancelled();
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Grid | Actions")
	bool bLoop = false;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Instanced, Category="Grid | Actions")
	TArray<TObjectPtr<UGridActionBase>> Steps;
private:
	void StartStep(int32 Index);
	void StopCurrentStep();
	
	int32 CurrentStep = INDEX_NONE;
	FIntPoint LastExecutedTile;
	TArray<FIntPoint> ChosenTiles;
};
