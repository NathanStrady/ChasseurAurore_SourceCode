// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "Component/ActorGridMovementComponent.h"
#include "CA_BattleContext.generated.h"

// TODO Nathan Strady : Fix the exception about an array (maybe Turn QUEUE since it is modified a lot)

class UGridCommandBase;
class AGridInstance;

USTRUCT(BlueprintType)
struct FMovementResult
{
	GENERATED_BODY()

	UPROPERTY(BlueprintReadOnly, Category="Battle")
	EGridMovementType MovementType = EGridMovementType::Walk;

	UPROPERTY(BlueprintReadOnly, Category="Battle")
	bool bWasBlocked = false;

	UPROPERTY(BlueprintReadOnly, Category="Battle")
	FIntPoint ImpactLocation = FIntPoint::ZeroValue;

	UPROPERTY(BlueprintReadOnly, Category="Battle")
	TArray<FIntPoint> ValidPath;
};

USTRUCT(BlueprintType)
struct FCA_BattleContext
{
	GENERATED_USTRUCT_BODY();
	
	friend class UCA_Battle;
	
public:
	TArray<TObjectPtr<ACA_Battler>> GetAvailableBattlers() const;
	const TSet<TObjectPtr<ACA_Battler>>& GetActiveBattlers() const { return ActiveBattlers; }
	AGridInstance* GetBattleGrid() const { return BattleGrid; }
	int32 GetCycleIndex() const { return CycleIndex; }
	

	bool IsCycleCompleted() const;
	bool HasBattlerOfTeam(const FGameplayTag& Team) const { return CountBattlersOfTeam(Team) > 0; }
	
	int32 CountBattlersOfTeam(const FGameplayTag& Team) const;
	
	bool CanBattlerAct(const ACA_Battler* Battler) const;
	bool MarkBattlerActed(const ACA_Battler* Battler);
	bool SetBattlerInGrid(ACA_Battler* Battler, const FIntPoint& Index) const;
	void RemoveBattlerFromGrid(ACA_Battler* Battler) const;
	
	bool HasBattlerMoved(ACA_Battler* Battler) const { return BattlersMoveOrigins.Contains(Battler); }
	const FIntPoint* FindMoveOrigin(ACA_Battler* Battler) const { return BattlersMoveOrigins.Find(Battler); }
	void SetMoveOrigin(ACA_Battler* Battler, const FIntPoint& Origin) { BattlersMoveOrigins.Add(Battler, Origin); }
	void ClearMoveOrigin(ACA_Battler* Battler) { BattlersMoveOrigins.Remove(Battler); }
	
	void StartCycle();
	
protected:
	UPROPERTY(Transient)
	TObjectPtr<AGridInstance> BattleGrid;
	
	UPROPERTY(Transient)
	TArray<TObjectPtr<UGridCommandBase>> GridCommandHistory = {};
	
	UPROPERTY(Transient)
	TSet<TObjectPtr<ACA_Battler>> ActiveBattlers = {}; 
	
	UPROPERTY(Transient)
	TSet<TObjectPtr<const ACA_Battler>> BattlersWhoActed = {};
	
	UPROPERTY(Transient)
	TMap<TObjectPtr<ACA_Battler>, FIntPoint> BattlersMoveOrigins;
	
	UPROPERTY(Transient)
	int32 CycleIndex = 0;
};
