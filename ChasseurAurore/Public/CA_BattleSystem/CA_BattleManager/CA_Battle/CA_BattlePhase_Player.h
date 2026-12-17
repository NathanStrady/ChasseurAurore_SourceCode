// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattlePhase.h"
#include "CA_BattlePhase_Player.generated.h"

/**
 * 
 */
UCLASS()
class CHASSEURAURORE_API UCA_BattlePhase_Player : public UCA_BattlePhase
{
	GENERATED_BODY()
	
	friend class UCA_Battle;
	
public:
	UCA_BattlePhase_Player();

	/** True while at least one player battler can still act. */
	virtual bool WantsToRun() const override;
	virtual void OnCycleEnded() override { bSkipped = false; }

	/** Gives control back to the battle (interrupt, or no battler left to act). */
	void Yield() { Finish(); }

protected:
	virtual void OnBegin() override
	{
		
	}
	
private:
	bool bSkipped = false;
};
