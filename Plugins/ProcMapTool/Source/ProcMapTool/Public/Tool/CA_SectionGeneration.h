// CA_SectionGeneration.h
#pragma once

#include "CoreMinimal.h"
#include "CA_RunGenerationNode.h"
#include "Map/SectionLayout.h"
#include "CA_SectionGeneration.generated.h"

UCLASS(MinimalAPI)
class UCA_SectionGeneration : public UCA_RunGenerationNode
{
	GENERATED_BODY()

public:
	UPROPERTY(EditAnywhere, Category="Generation", meta=(ClampMin="1"))
	int32 NumWagon = 4;

	int32 GetNumWagons() const { return NumWagon; }

	bool Generate(FSectionLayout& OutSection);
};