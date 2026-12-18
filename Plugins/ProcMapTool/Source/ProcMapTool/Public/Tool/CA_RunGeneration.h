// CA_RunGeneration.h
#pragma once

#include "CoreMinimal.h"
#include "CA_RunGenerationNode.h"
#include "CA_FloorGeneration.h"
#include "Map/MapLayout.h"
#include "CA_RunGeneration.generated.h"

UCLASS(MinimalAPI)
class UCA_RunGeneration : public UCA_RunGenerationNode
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Instanced, Category="Generation")
	TArray<TObjectPtr<UCA_FloorGeneration>> FloorsConfig;
	
	bool Generate(FMapLayout& OutMapLayout);

	virtual void GetChildNodes(TArray<UCA_RunGenerationNode*>& OutNodes) const override
	{
		for (UCA_FloorGeneration* Floor : FloorsConfig)
		{
			OutNodes.Add(Floor);
		}
	}
	
	bool LinkFloors(FMapLayout& OutMapLayout);
	
	bool LinkTwoFloors(FFloorLayout& Lower, const FFloorLayout& Upper);
};