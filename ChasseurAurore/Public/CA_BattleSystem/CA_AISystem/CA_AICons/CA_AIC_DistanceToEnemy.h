// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattleSystem/CA_AISystem/CA_AIConsideration.h"
#include "CA_BattleSystem/CA_Battler/CA_Monster.h"
#include "CA_AIC_DistanceToEnemy.generated.h"

/**
 * 
 */
UCLASS(meta=(DisplayName="Distance To Nearest Enemy"))
class CHASSEURAURORE_API UCA_AIC_DistanceToEnemy : public UCA_AIConsideration
{
	GENERATED_BODY()
	
protected:
	
	UPROPERTY(EditAnywhere)
	int32 MaxDistance = 10;
	
	virtual float GetInput(const FCA_AIContext& Ctx, const FCA_AICandidate& Candidate) const override
	{
		int32 Best = MaxDistance;
		for (const ACA_Battler* Enemy : Ctx.Enemies)
		{
			Best = FMath::Min(Best, UGridUtilities::GetMinimumCostBetweenTwoTiles(Candidate.DestinationTile, Enemy->GetIndex()));
		}
		return static_cast<float>(Best) / static_cast<float>(FMath::Max(MaxDistance, 1));
	};
};
