// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/NoExportTypes.h"
#include "ProcRunTreeItem.generated.h"

class UCA_RunGenerationNode;
/**
 * 
 */
UCLASS()
class PROCMAPTOOLEDITOR_API UProcRunTreeItem : public UObject
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintReadOnly, Category = "ProcRun")
	TObjectPtr<UCA_RunGenerationNode> Node;

	UPROPERTY(BlueprintReadOnly, Category = "ProcRun")
	FString Key;

	UPROPERTY(BlueprintReadOnly, Category = "ProcRun")
	FText DisplayName;
	
	UPROPERTY()
	TObjectPtr<UProcRunTreeItem> Parent;

	UPROPERTY()
	TArray<TObjectPtr<UProcRunTreeItem>> Children;
	
	UFUNCTION(BlueprintPure, Category = "ProcRun")
	int32 GetDepth() const
	{
		int32 Depth = 0;
		for (const TCHAR Char : Key)
		{
			Depth += (Char == TEXT('/')) ? 1 : 0;
		}
		return Depth;
	}
};
