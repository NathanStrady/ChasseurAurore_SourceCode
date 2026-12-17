#pragma once

#include "CoreMinimal.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleContext.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase_Contchouctor.h"
#include "UObject/Object.h"
#include "UObject/ObjectKey.h"
#include "CA_Battle.generated.h"

class ACA_Monster;
class ACA_Battler;
class UCA_BattlePhase_Abyss;
class UCA_BattlePhase_Player;
class UCA_BattleDefinition;
class UCA_GameEffect;
class AGridInstance;

UENUM(BlueprintType)
enum class ECA_BattleResult : uint8
{
	Victory,
	Defeat
};

UCLASS(Blueprintable, DisplayName="Battle")
class CHASSEURAURORE_API UCA_Battle : public UObject
{
	GENERATED_BODY()

	friend class UCA_BattleManager;

public:
	UFUNCTION(BlueprintPure, Category="Battle")
	FCA_BattleContext GetContext() const { return Context; }

	UFUNCTION(BlueprintPure, Category="Battle")
	const UCA_BattleDefinition* GetDefinition() const { return Definition; }

	UFUNCTION(BlueprintPure, Category="Battle")
	bool IsBattleActive() const { return bBattleActive; }

	UFUNCTION(BlueprintPure, Category="Battle|Phase")
	ECA_BattlePhase GetCurrentPhase() const { return CurrentPhase; }

	UFUNCTION(BlueprintCallable, Category="Battle")
	bool AddBattlerInCombat(ACA_Battler* Battler, const FIntPoint& Index);

	UFUNCTION(BlueprintCallable, Category="Battle")
	bool MoveBattlerInCombat(ACA_Battler* Battler, const TArray<FIntPoint>& Path);

	UFUNCTION(BlueprintCallable, Category="Battle")
	bool CancelBattlerMove(ACA_Battler* Battler);

	UFUNCTION(BlueprintCallable, Category="Battle")
	bool PushBattlerInCombat(ACA_Battler* Battler, const FIntPoint& Direction, const int32 Power, FMovementResult& OutMovementResult);

	UFUNCTION(BlueprintCallable, Category="Battle")
	bool PushAllBattlerInCombatInOneDirection(const FIntPoint& Direction, const int32 Power, TMap<ACA_Battler*, FMovementResult>& OutMovementResults);

	UFUNCTION(BlueprintCallable, Category="Battle")
	void ResolvePushCollision(ACA_Battler* PushedBattler, const FMovementResult& Result, TSubclassOf<UCA_GameEffect> Effect) const;

	UFUNCTION(BlueprintPure, Category="Battle")
	bool IsPushInProgress() const { return Conductor && Conductor->IsPushInProgress(); }

	UFUNCTION(BlueprintCallable, Category="Battle")
	bool RemoveBattlerFromCombat(ACA_Battler* Battler);

	UFUNCTION(BlueprintCallable, Category="Battle")
	void EndBattlerTurn(ACA_Battler* Battler);

	UFUNCTION(BlueprintPure, Category="Battle|Round")
	int32 GetRoundIndex() const { return Context.GetCycleIndex(); }

	UFUNCTION(BlueprintPure, Category="Battle|Round")
	bool CanBattlerAct(const ACA_Battler* Battler) const
	{
		return CurrentPhase == ECA_BattlePhase::Player && Context.CanBattlerAct(Battler);
	}

	/** True while the player may end the cycle early. */
	UFUNCTION(BlueprintPure, Category="Battle|Round")
	bool CanEndCycle() const;

	/** Gives up the remaining player turns of this cycle. */
	UFUNCTION(BlueprintCallable, Category="Battle|Round")
	bool RequestEndCycle();
	
	/** True if the player may end this battler's turn right now (player phase open, battler can still act). */
	UFUNCTION(BlueprintPure, Category="Battle|Round")
	bool CanEndBattlerTurn(const ACA_Battler* Battler) const
	{
		return CanEndCycle() && IsValid(Battler) && CanBattlerAct(Battler);
	}

	/** Ends a player battler's turn from the UI. Same rules as an action that consumes the turn. */
	UFUNCTION(BlueprintCallable, Category="Battle|Round")
	bool RequestEndBattlerTurn(ACA_Battler* Battler);

	DECLARE_MULTICAST_DELEGATE_OneParam(FBattleOnCanEndCycleChangedSignature, bool);
	FBattleOnCanEndCycleChangedSignature OnCanEndCycleChanged;

	UFUNCTION(BlueprintPure, Category="Battle|AI")
	bool IsAIPhaseActive() const { return CurrentPhase == ECA_BattlePhase::Abyss; }

	UFUNCTION(BlueprintPure, Category="Battle")
	bool HasBattlerMoved(ACA_Battler* Battler) const { return Context.HasBattlerMoved(Battler); }

	UFUNCTION(BlueprintPure, Category="Battle|Round")
	TArray<ACA_Battler*> GetAvailableBattlers() const { return Context.GetAvailableBattlers(); }

	TArray<TObjectPtr<ACA_Battler>> GetBattlersInCombat() const { return Context.GetActiveBattlers().Array(); }
	bool IsInCombat(ACA_Battler* Battler) const { return Context.GetActiveBattlers().Contains(Battler); }

	/** Ends the battle if one team has no battler left. */
	void EvaluateEnd();
	int32 GetJoinOrder(const ACA_Battler* Battler) const;
	UCA_BattlePhase_Contchouctor* GetConductor() const { return Conductor; }

	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnBattlerAddedSignature, ACA_Battler*, const FIntPoint&);
	FOnBattlerAddedSignature OnBattlerAdded;

	DECLARE_MULTICAST_DELEGATE_TwoParams(FOnBattlerMovedSignature, const ACA_Battler*, const FMovementResult&);
	FOnBattlerMovedSignature OnBattlerMoved;

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnBattlerRemovedSignature, ACA_Battler*);
	FOnBattlerRemovedSignature OnBattlerRemoved;

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnRoundStarted, int32 /*RoundIndex*/);
	FOnRoundStarted OnRoundStarted;

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnCycleStartedSignature, int32);
	FOnCycleStartedSignature OnCycleStarted;

	DECLARE_MULTICAST_DELEGATE_OneParam(FOnPhaseSignature, ECA_BattlePhase);
	FOnPhaseSignature OnPhaseStarted;
	FOnPhaseSignature OnPhaseEnded;

	DECLARE_MULTICAST_DELEGATE(FOnAIPhaseSignature);
	FOnAIPhaseSignature OnAIPhaseStarted;
	FOnAIPhaseSignature OnAIPhaseEnded;

	DECLARE_MULTICAST_DELEGATE_OneParam(FBattleOnConductorCreated, UCA_BattlePhase_Contchouctor*);
	FBattleOnConductorCreated OnConductorCreated;

	DECLARE_MULTICAST_DELEGATE_OneParam(FBattleOnBattlerTurnEndedSignature, ACA_Battler*);
	FBattleOnBattlerTurnEndedSignature OnBattlerTurnEnded;

	DECLARE_MULTICAST_DELEGATE_OneParam(FBattleOnAiTurnStartedSignature, ACA_Monster*);
	FBattleOnAiTurnStartedSignature OnAITurnStarted;

	DECLARE_MULTICAST_DELEGATE_OneParam(FBattleOnBattleStartedSignature, UCA_Battle*);
	FBattleOnBattleStartedSignature OnBattleStarted;

	DECLARE_MULTICAST_DELEGATE_OneParam(FBattleOnBattleEndedSignature, ECA_BattleResult);
	FBattleOnBattleEndedSignature OnBattleEnded;

protected:
	UPROPERTY(Transient)
	FCA_BattleContext Context;

	FOnConductorNextPushScheduledSignature OnConductorNextPushScheduled;
	FOnConductorPushStateChangedSignature OnConductorPushStateChanged;

	UFUNCTION(BlueprintCallable, Category="Battle")
	void StartCycle();

	UFUNCTION(BlueprintCallable, Category="Battle")
	void StartBattle(const TArray<ACA_Battler*>& Battlers, const UCA_BattleDefinition* InDefinition, int32 Seed, const TMap<ACA_Battler*, FIntPoint>& SpawnTiles);

private:
	bool InitBattle(AGridInstance* Grid);
	void InitPhases(int32 Seed);
	void ShutdownPhases();
	void RunNextPhase();
	UCA_BattlePhase* FindNextPhase() const;
	void InternalOnPhaseFinished();

	void EndCycle();
	void EndBattle(ECA_BattleResult Result);
	
	/** Stops the battle without any result (grid unbound, phases shut down). */
	void AbortBattle();
	void UpdateCanEndCycle();

	bool ApplyBattlerMovement(ACA_Battler* Battler, const FMovementResult& Movement) const;
	void ApplyCollisionEffect(const ACA_Battler* Target, TSubclassOf<UCA_GameEffect> EffectClass) const;

	void InternalOnPushStateChanged(bool bInProgress);
	void InternalOnNextPushScheduled(const FIntPoint& Direction, const int32 CyclesRemaining);
	void InternalOnAllBattlersPushed(const FIntPoint& Direction, const TMap<ACA_Battler*, FMovementResult>& Results);

	UFUNCTION()
	void InternalOnGridGenerated();

	UFUNCTION()
	void InternalOnTileDataUpdated(const FIntPoint& Index);

	UPROPERTY(Transient)
	TObjectPtr<const UCA_BattleDefinition> Definition;

	UPROPERTY(Transient)
	TObjectPtr<UCA_BattlePhase_Contchouctor> Conductor;

	UPROPERTY(Transient)
	TObjectPtr<UCA_BattlePhase_Abyss> Abyss;

	UPROPERTY(Transient)
	TObjectPtr<UCA_BattlePhase_Player> PlayerPhase;

	/** Sorted by priority, highest first. */
	UPROPERTY(Transient)
	TArray<TObjectPtr<UCA_BattlePhase>> Phases;

	UPROPERTY(Transient)
	TSubclassOf<UCA_GameEffect> CollisionEffect;

	UPROPERTY(Transient)
	bool bBattleActive = false;

	bool bCanEndCycleCached = false;

	ECA_BattlePhase CurrentPhase = ECA_BattlePhase::None;

	TMap<TObjectKey<ACA_Battler>, int32> JoinOrder;
	int32 NextJoinOrder = 0;
};