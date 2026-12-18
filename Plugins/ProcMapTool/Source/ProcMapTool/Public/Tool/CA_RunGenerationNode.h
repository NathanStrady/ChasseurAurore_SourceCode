// CA_RunGenerationNode.h
#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CA_RunGenerationNode.generated.h"

UCLASS(MinimalAPI, Abstract, EditInlineNew)
class UCA_RunGenerationNode : public UObject
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="Generation Node")
	FText Label;

	UFUNCTION(BlueprintPure, Category="Generation Node")
	virtual void GetChildNodes(TArray<UCA_RunGenerationNode*>& OutNodes) const {}
};