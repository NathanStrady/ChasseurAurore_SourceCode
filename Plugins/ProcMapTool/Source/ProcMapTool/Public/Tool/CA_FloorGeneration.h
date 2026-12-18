// CA_FloorGeneration.h
#pragma once

#include "CoreMinimal.h"
#include "CA_RunGenerationNode.h"
#include "CA_SectionGeneration.h"
#include "Map/FloorLayout.h"
#include "CA_FloorGeneration.generated.h"

UCLASS(MinimalAPI)
class UCA_FloorGeneration : public UCA_RunGenerationNode
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Instanced, Category="Generation")
	TArray<TObjectPtr<UCA_SectionGeneration>> SectionsConfig;

	int32 GetNumSections() const { return SectionsConfig.Num(); }

	bool Generate(FFloorLayout& OutFloor);

	virtual void GetChildNodes(TArray<UCA_RunGenerationNode*>& OutNodes) const override
	{
		for (UCA_SectionGeneration* Section : SectionsConfig)
		{
			OutNodes.Add(Section);
		}
	}
};