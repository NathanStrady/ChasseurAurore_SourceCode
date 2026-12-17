// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Battle/CA_Battle.h"
#include "CA_BattleContext.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "Subsystems/WorldSubsystem.h"
#include "CA_BattleManager.generated.h"


class ACA_Monster;
class UCA_BattleDefinition;
class AGridInstance;

CHASSEURAURORE_API DECLARE_LOG_CATEGORY_EXTERN(LogBattleDebug, Log, All);

UCLASS(meta=(DisplayName = "Battle Manager"))
class CHASSEURAURORE_API UCA_BattleManager : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	/**
	 * Creates and starts a battle instance from a definition.
	 *
	 * @param Battlers Battlers taking part in the battle.
	 * @param Grid Grid the battle is played on.
	 * @param Definition  Static description of the battle. Falls back to the project default if null.
	 * @param Seed Seed for every random roll of the battle (derive it from the run seed and the encounter).
	 */
	UFUNCTION(BlueprintCallable, Category="Battle Manager", DisplayName="Start Battle")
	bool CreateBattle(const TArray<ACA_Battler*>& Battlers, AGridInstance* Grid, const UCA_BattleDefinition* Definition, int32 Seed, const TMap<ACA_Battler*, FIntPoint>& SpawnTiles);
	
	UFUNCTION(BlueprintCallable, Category="Battle Manager", DisplayName="End Battle")
	bool DestroyBattle();
	
	UFUNCTION(BlueprintPure, Category="Battle Manager", DisplayName="Get Current Battle")
	UCA_Battle* GetCurrentBattle() const { return CurrentBattle; }

	UFUNCTION(BlueprintPure, Category="Battle Manager", DisplayName="Is Current Battle Active")
	bool IsCurrentBattleActive() const { return CurrentBattle && CurrentBattle->IsBattleActive(); }

	UFUNCTION(BlueprintCallable, Category = "Battle Manager")
	bool RequestEndCycle() { return CurrentBattle && CurrentBattle->RequestEndCycle(); }

	UFUNCTION(BlueprintPure, Category = "Battle Manager")
	bool CanEndCycle() const { return CurrentBattle && CurrentBattle->CanEndCycle(); }
	
	UFUNCTION(BlueprintCallable, Category = "Battle Manager")
	bool RequestEndBattlerTurn(ACA_Battler* Battler) { return CurrentBattle && CurrentBattle->RequestEndBattlerTurn(Battler); }

	UFUNCTION(BlueprintPure, Category = "Battle Manager")
	bool CanEndBattlerTurn(const ACA_Battler* Battler) const { return CurrentBattle && CurrentBattle->CanEndBattlerTurn(Battler); }
	
	virtual void Deinitialize() override;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBattleCreatedSignature, UCA_Battle*, Battle);
	UPROPERTY(BlueprintAssignable, Category = "Battle Manager")
	FOnBattleCreatedSignature OnBattleCreated;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FOnBattleDestroyedSignature, UCA_Battle*, Battle);
	UPROPERTY(BlueprintAssignable, Category = "Battle Manager")
	FOnBattleDestroyedSignature OnBattleDestroyed;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBattleManagerBattlerAddedSignature, ACA_Battler*, Battler, const FIntPoint&, Index);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | Events")
	FBattleManagerBattlerAddedSignature OnBattlerAdded;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBattleManagerBattlerMovedSignature, const ACA_Battler*, Battler, const FMovementResult&, MovementResult);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | Events")
	FBattleManagerBattlerMovedSignature OnBattlerMoved;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerBattlerRemovedSignature, ACA_Battler*, Battler);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | Events")
	FBattleManagerBattlerRemovedSignature OnBattlerRemoved;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerCycleStartedSignature, int32, RoundIndex);
	UPROPERTY(BlueprintAssignable, Category = "Battle Manager")
	FBattleManagerCycleStartedSignature OnCycleStarted;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerBattlerTurnEndedSignature, ACA_Battler*, Battler);
	UPROPERTY(BlueprintAssignable, Category = "Battle Manager")
	FBattleManagerBattlerTurnEndedSignature OnBattlerTurnEnded;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerBattleStartedSignature, UCA_Battle*, CurrentBattle);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | Events")
	FBattleManagerBattleStartedSignature OnBattleStarted;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerBattleEndedSignature, ECA_BattleResult, Result);
	UPROPERTY(BlueprintAssignable, Category = "Battle Manager")
	FBattleManagerBattleEndedSignature OnBattleEnded;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FBattleManagerContchouctorOnNextPushScheduledSignature, const FIntPoint&, Direction, int32, CycleRemaining);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager")
	FBattleManagerContchouctorOnNextPushScheduledSignature OnContchouctorNextPushScheduled;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerContchouctorPushStateChangedSignature, bool, bInProgress);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | Events")
	FBattleManagerContchouctorPushStateChangedSignature OnContchouctorPushStateChanged;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FBattleManagerAIPhaseSignature);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | AI")
	FBattleManagerAIPhaseSignature OnAIPhaseStarted;
	
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | AI")
	FBattleManagerAIPhaseSignature OnAIPhaseEnded;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerAITurnStartedSignature, ACA_Monster*, Monster);
	UPROPERTY(BlueprintAssignable, Category="Battle Manager | AI")
	FBattleManagerAITurnStartedSignature OnAITurnStarted;
	
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FBattleManagerCanEndCycleChangedSignature, bool, bCanEndCycle);
	UPROPERTY(BlueprintAssignable, Category = "Battle Manager")
	FBattleManagerCanEndCycleChangedSignature OnCanEndCycleChanged;
	
private:
	const UCA_BattleDefinition* ResolveDefinition(const UCA_BattleDefinition* Override) const;

	void BindBattle(UCA_Battle& Battle);
	void UnbindBattle(UCA_Battle& Battle) const;

	void InternalCycleStarted(int32 CycleIndex);
	void InternalBattlerTurnEnded(ACA_Battler* Battler);
	void InternalBattleStarted(UCA_Battle* Battle);
	void InternalBattleEnded(ECA_BattleResult Result);
	void InternalBattlerAdded(ACA_Battler* Battler, const FIntPoint& Index);
	void InternalBattlerMoved(const ACA_Battler* Battler, const FMovementResult& Result);
	void InternalBattlerRemoved(ACA_Battler* Battler);
	void InternalAIPhaseStarted();
	void InternalAIPhaseEnded();
	void InternalAITurnStarted(ACA_Monster* Monster);
	void InternalCanEndCycleChanged(bool bCanEndCycle);
	void InternalContchouctorNextPushScheduled(const FIntPoint& Direction, int32 CyclesRemaining);
	void InternalContchouctorPushStateChanged(bool bInProgress);
	
	UPROPERTY(Transient)
	TObjectPtr<UCA_Battle> CurrentBattle = nullptr;
};