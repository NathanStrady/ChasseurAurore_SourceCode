// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattleSystem/CA_AISystem/CA_AIConsideration.h"
#include "CA_AIC_AttackOpportunity.generated.h"

/**
 * 
 */
UCLASS(meta=(DisplayName="Attack Opportunity From Tile"))
class CHASSEURAURORE_API UCA_AIC_AttackOpportunity : public UCA_AIConsideration
{
	GENERATED_BODY()
	
protected:
	virtual float GetInput(const FCA_AIContext& Ctx, const FCA_AICandidate& Candidate) const override
	{
		return 0.0f;
	}
};
