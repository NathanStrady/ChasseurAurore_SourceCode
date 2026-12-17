// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_GridCommandBattle.h"
#include "CA_GridCommandMove.generated.h"

UCLASS(DisplayName="Grid Commande Move")
class CHASSEURAURORE_API UCA_GridCommandMove : public UCA_GridCommandBattle
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintCallable, Category="Grid Command")
	void SetPath(const TArray<FIntPoint>& InPath);
	
protected:
	virtual bool InternalExecute() override;
	virtual bool InternalUndo() override;

	UPROPERTY(VisibleAnywhere, meta=(ToolTip="The current path towards the destination."))
	TArray<FIntPoint> Path; 
	
private:
	FIntPoint From = FIntPoint::NoneValue;
	FIntPoint To = FIntPoint::NoneValue;
};
