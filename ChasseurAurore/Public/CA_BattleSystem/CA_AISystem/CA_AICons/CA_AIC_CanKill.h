// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattleSystem/CA_AISystem/CA_AIConsideration.h"
#include "CA_AIC_CanKill.generated.h"

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_AIC_CanKill : public UCA_AIConsideration
{
	GENERATED_BODY()
	
protected:
	virtual float GetInput(const FCA_AIContext& Ctx, const FCA_AICandidate& Candidate) const override
	{
		if (!Candidate.Target) return 0.0f;
		return 0.f;
	}
};
