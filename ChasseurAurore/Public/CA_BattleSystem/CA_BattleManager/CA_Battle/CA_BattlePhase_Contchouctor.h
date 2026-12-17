// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_BattlePhase.h"
#include "CA_BattlePhase_Contchouctor.generated.h"

struct FMovementResult;
class ACA_Battler;
class UActorGridMovementComponent;

UENUM(BlueprintType)
enum class EBattlePhasePushDirectionMode : uint8
{
	Fixed,
	Sequence,
	Random,
	RandomNoRepeat
};

UENUM(BlueprintType)
enum class EBattlePhasePushTimingMode : uint8
{
	Fixed,
	Range,
	ChancePerCycle
};

USTRUCT(BlueprintType)
struct FBattlePhasePushTiming
{
	GENERATED_BODY()

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Timing")
	EBattlePhasePushTimingMode TimingMode = EBattlePhasePushTimingMode::Range;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Timing", meta=(ClampMin="1"))
	int32 MinCycles = 3;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Timing", meta=(ClampMin="1", EditCondition="TimingMode != EBattlePhasePushTimingMode::Fixed", EditConditionHides))
	int32 MaxCycles = 5;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Timing", meta=(ClampMin="0", ClampMax="1", EditCondition="TimingMode == EBattlePhasePushTimingMode::ChancePerCycle", EditConditionHides))
	float ChancePerCycle = 0.3f;
};

UCLASS(DisplayName="Conductor Settings")
class CHASSEURAURORE_API UCA_BattlePhase_ConductorSettings : public UDataAsset
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Timing")
	FBattlePhasePushTiming FirstPush;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Timing")
	FBattlePhasePushTiming Interval;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Push", meta=(ClampMin="1"))
	int32 Power = 1;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Direction")
	EBattlePhasePushDirectionMode DirectionMode = EBattlePhasePushDirectionMode::Random;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Direction")
	TArray<FIntPoint> Directions = { FIntPoint(-1, 0), FIntPoint(1, 0), FIntPoint(0, -1), FIntPoint(0, 1) };
};

DECLARE_MULTICAST_DELEGATE_TwoParams(FOnConductorNextPushScheduledSignature, const FIntPoint&, int32);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnConductorPushStateChangedSignature, bool);

using FPushedBattlerMap = TMap<ACA_Battler*, FMovementResult>;
DECLARE_MULTICAST_DELEGATE_TwoParams(FOnConductorAllBattlersPushedSignature, const FIntPoint&, const FPushedBattlerMap&);

// TODO : Nathan Strady - Fix a bug when a push ability is used and when it is the conductor turn, 
// the conductor override the push animation of the ability for making his push.

/** Phase that periodically pushes every battler when the train turns. */
UCLASS(DisplayName="Contchouctor")
class CHASSEURAURORE_API UCA_BattlePhase_Contchouctor : public UCA_BattlePhase
{
	GENERATED_BODY()

	friend class UCA_Battle;

public:
	UCA_BattlePhase_Contchouctor();

	void Setup(const UCA_BattlePhase_ConductorSettings* Settings, int32 Seed);
	virtual void Shutdown() override;
	virtual void OnCycleEnded() override;
	virtual bool WantsToRun() const override { return bPushDue; }

	UFUNCTION(BlueprintPure, Category="Conductor")
	bool IsActive() const { return CyclesUntilNextPush != INDEX_NONE; }

	UFUNCTION(BlueprintPure, Category="Conductor")
	bool IsPushInProgress() const { return bPushInProgress; }

	UFUNCTION(BlueprintPure, Category="Conductor")
	FIntPoint GetNextDirection() const { return NextDirection; }

	UFUNCTION(BlueprintPure, Category="Conductor")
	int32 GetCyclesUntilNextPush() const { return CyclesUntilNextPush; }

protected:
	virtual void OnBegin() override;
	

	FOnConductorNextPushScheduledSignature OnNextPushScheduled;
	FOnConductorPushStateChangedSignature OnPushStateChanged;
	FOnConductorAllBattlersPushedSignature OnAllBattlersPushed;

private:
	void ScheduleNextPush(const FBattlePhasePushTiming& Timing);
	int32 RollCycles(const FBattlePhasePushTiming& Timing) const;
	FIntPoint PickNextDirection();
	
	
	void ExecutePush();
	void TryFinishPush();
	void InternalPushMovementFinished(bool bCompleted, TWeakObjectPtr<UActorGridMovementComponent> Comp);

	
	UPROPERTY(Transient)
	TMap<ACA_Battler*, FMovementResult> PushResults;
	
	FDelegateHandle BattlerRemovedHandle;
	FRandomStream RandomStream;
	FBattlePhasePushTiming FirstPush;
	FBattlePhasePushTiming Interval;
	int32 Power = 1;
	EBattlePhasePushDirectionMode DirectionMode = EBattlePhasePushDirectionMode::Random;
	TArray<FIntPoint> Directions;

	bool bPushDue = false;
	bool bPushInProgress = false;
	TMap<TWeakObjectPtr<UActorGridMovementComponent>, FDelegateHandle> PendingMovements;

	int32 CyclesUntilNextPush = INDEX_NONE;
	int32 SequenceIndex = 0;
	FIntPoint NextDirection = FIntPoint::ZeroValue;
	TArray<int32> AvailableIndices;
};
