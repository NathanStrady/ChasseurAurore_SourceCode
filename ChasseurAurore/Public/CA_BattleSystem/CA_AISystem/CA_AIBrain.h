// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattleSystem/CA_AISystem/CA_AITypes.h"
#include "CA_AIBrain.generated.h"

// TODO : Make a priority queue to determine, if the AI play at the same time, who will be the first to play
// TODO : Begin Turn of AI that broadcast the fact that he started his turn to lock the inputs of the controller

class UCA_SkillGridAbility;
class UCA_BaseAbilitySystemComponent;
class UCA_GridAbility;
class UCA_SkillGroupAbility;
struct FCA_BattleContext;
struct FCA_AIContext;
class UCA_AIProfile;
class UCA_Battle;

DECLARE_MULTICAST_DELEGATE(FCA_OnAiTurnFinished);

/**
 * Brain of our AI : Will decide of the action that a enemy will make
 * depending the situation, position, and other variables.
 */
UCLASS(ClassGroup=(AI), meta=(BlueprintSpawnableComponent))
class CHASSEURAURORE_API UCA_AIBrain : public UActorComponent
{
	GENERATED_BODY()

public:
	
	UFUNCTION(BlueprintCallable, Category="AI")
	void BeginTurn(const FCA_AIContext& InContext);
	
	// UCA_Battle listens to this to end the turn
	FCA_OnAiTurnFinished OnTurnFinished;
	
	FCA_AIContext BuildContext(const FCA_BattleContext& InContext) const;
	
	/**
	 * Handle the attack preview of the AI
	 */
	bool PlanTelegraph(const FCA_AIContext& InContext);
	void ClearTelegraph();
	bool HasTelegraph() const {return LockedTelegraph.IsSet();};

protected:
	
	UPROPERTY(EditAnywhere, Category="AI")
	TObjectPtr<UCA_AIProfile> Profile = nullptr;
	
	// Safety net against infinite loops
	UPROPERTY(EditAnywhere, Category="AI")
	int32 MaxActionsPerTurn = 4;
	
	// 4 Step of one decision
	void StepDecision();
	
	void GenerateCandidates(UCA_GridAbility* Ability, ECA_AITargeting Targeting,
							TArray<FCA_AICandidate>& OutCandidates) const;
	
	float ScoreCandidate(const FCA_AICandidate& Candidate, const FCA_AIActionScorer& Scorer) const;
	
	void Execute(const FCA_AICandidate& C);
	
	void HandleAbilityEnded(UCA_GameAbility* Ability);
	
	void ClearAbilityBinding();
	
	void RefreshContext();
	
	void ComputeReachableTiles();
	
	TArray<FIntPoint> BuildPathTo(const FIntPoint& Destination) const;

	UCA_GridAbility* FindUsableAbility(TSubclassOf<UCA_GridAbility> AbilityClass) const;
	
	virtual void GetTargetsInRange(const UCA_SkillGridAbility* Ability, const FIntPoint& FromTile,
						   const TArray<TObjectPtr<ACA_Battler>>& Pool,
						   TArray<ACA_Battler*>& OutTargets) const;
	virtual bool CanUseAbility(TSubclassOf<UCA_GameAbility> Ability) const;
	
	void OnActionFinished();
	
	void FinishTurn();
	
	void ExecuteTelegraph();
	
	TArray<FIntPoint> ComputeZoneTiles(const UCA_GridAbility* Ability, const FIntPoint& Origin, const FIntPoint& TargetTile) const;
	
	FDelegateHandle EndedHandle;
	
	TSubclassOf<UCA_GameAbility> PendingAbilityClass;
	
	TSet<TSubclassOf<UCA_GameAbility>> UsedAbilities;
	
	UPROPERTY(Transient)
	FCA_AIContext Context;
	UPROPERTY(Transient)
	FCA_AITelegraph LockedTelegraph;
	FCA_AICandidate Pending;
	
	UPROPERTY(EditAnywhere, Category="AI")
	int32 ActionsDone = 0;
};
