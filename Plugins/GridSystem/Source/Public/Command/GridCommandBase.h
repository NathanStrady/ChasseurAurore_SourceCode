// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "GridCommandBase.generated.h"


struct FGridActionContext;

UCLASS(Abstract, Blueprintable, EditInlineNew, DisplayName="Grid Command")
class GRIDSYSTEM_API UGridCommandBase : public UObject
{
	GENERATED_BODY()
	
public:
	/** @return . */
	UFUNCTION(BlueprintCallable, Category="Grid | Grid Command")
	bool Execute();

	/** @return . */
	UFUNCTION(BlueprintCallable, Category="Grid | Grid Command")
	bool Undo();

	UPROPERTY(BlueprintReadWrite, Category="Grid | Grid Command")
	TArray<FIntPoint> Tiles;

protected:
	UFUNCTION(BlueprintImplementableEvent, DisplayName="Execute", Category="Grid | Grid Command")
	void BP_Execute();

	UFUNCTION(BlueprintImplementableEvent, DisplayName="Undo", Category="Grid | Grid Command")
	void BP_Undo();
	
	virtual bool InternalExecute() { BP_Execute(); return true; }
	virtual bool InternalUndo()    { BP_Undo();    return true; }

private:
	bool bExecuted = false;
};
