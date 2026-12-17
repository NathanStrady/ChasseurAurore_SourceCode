// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattlePhase.h"
#include "CA_BattlePhase_Abyss.generated.h"


class ACA_Monster;

struct FBattlePhaseAITurnEntry
{
	TWeakObjectPtr<ACA_Monster> Monster;
	int32 Priority = 0;
	int32 JoinOrder = 0;
};
	
struct FBattlePhaseAITurnPredicate
{
	bool operator()(const FBattlePhaseAITurnEntry& A, const FBattlePhaseAITurnEntry& B) const
	{
		return A.Priority != B.Priority ? A.Priority > B.Priority : A.JoinOrder < B.JoinOrder;
	}
};

UCLASS()
class CHASSEURAURORE_API UCA_BattlePhase_Abyss : public UCA_BattlePhase
{
	GENERATED_BODY()
	
	friend class UCA_Battle;
	
public:
	UCA_BattlePhase_Abyss();
	virtual void Shutdown() override;
	virtual bool WantsToRun() const override { return !TurnQueue.IsEmpty(); }

	/** Call once per resolved player action. Queues the monsters whose counter reaches zero. */
	void NotifyPlayerAction();
	void NotifyEndCycle(int32 TickCount);
	
protected:
	virtual void OnBegin() override;
	
private:
	void ProcessNextTurn();
	void TickMonstersAndEnqueue();
	bool TryEnqueueMonster(ACA_Monster* Monster);
	void InternalMonsterTurnFinished(ACA_Monster* Monster);
	void UnbindActiveMonster();
	
	TArray<FBattlePhaseAITurnEntry> TurnQueue;
	TWeakObjectPtr<ACA_Monster> ActiveMonster;
	FDelegateHandle ActiveFinishedHandle;
};
