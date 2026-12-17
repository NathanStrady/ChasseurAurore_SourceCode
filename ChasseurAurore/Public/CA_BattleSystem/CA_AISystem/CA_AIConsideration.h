// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "Curves/CurveFloat.h"
#include "CA_BattleSystem/CA_AISystem/CA_AITypes.h"
#include "CA_AIConsideration.generated.h"

/**
 * 
 */
UCLASS(Abstract, Blueprintable, EditInlineNew, DefaultToInstanced, CollapseCategories)
class CHASSEURAURORE_API UCA_AIConsideration : public UObject
{
	GENERATED_BODY()
	
	public:
	
	float Evaluate(const FCA_AIContext& Ctx, const FCA_AICandidate& Candidate) const;

protected:
	virtual float GetInput(const FCA_AIContext& Ctx, const FCA_AICandidate& Candidate) const 
		PURE_VIRTUAL(UCA_AIConsideration::GetInput, return 0.0f;);
	
	UPROPERTY(EditAnywhere, Category="AI")
	FRuntimeFloatCurve ResponseCurve;
};
