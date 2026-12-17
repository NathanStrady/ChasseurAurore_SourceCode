#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_BattlePhase_Contchouctor.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"

UCA_BattlePhase_Contchouctor::UCA_BattlePhase_Contchouctor()
{
	Type = ECA_BattlePhase::Conductor;
	Priority = 300;
}

void UCA_BattlePhase_Contchouctor::Setup(const UCA_BattlePhase_ConductorSettings* Settings, int32 Seed)
{
	RandomStream.Initialize(Seed);
	SequenceIndex = 0;
	NextDirection = FIntPoint::ZeroValue;
	CyclesUntilNextPush = INDEX_NONE;
	bPushDue = false;
	Directions.Reset();
	AvailableIndices.Reset();

	if (!IsValid(Settings))
	{
		return;
	}

	FirstPush = Settings->FirstPush;
	Interval = Settings->Interval;
	Power = FMath::Max(Settings->Power, 1);
	DirectionMode = Settings->DirectionMode;

	for (const FIntPoint& Direction : Settings->Directions)
	{
		Directions.AddUnique(Direction);
	}

	if (Directions.IsEmpty())
	{
		UE_LOG(LogTemp, Warning, TEXT("%s::Setup(): %s has no valid direction, the conductor stays inactive."),
			*GetNameSafe(this), *GetNameSafe(Settings));
		return;
	}

	ScheduleNextPush(FirstPush);
}


void UCA_BattlePhase_Contchouctor::OnCycleEnded()
{
	if (!IsActive())
	{
		return;
	}

	bPushDue = --CyclesUntilNextPush <= 0;
	if (!bPushDue)
	{
		OnNextPushScheduled.Broadcast(NextDirection, CyclesUntilNextPush);
	}
}

void UCA_BattlePhase_Contchouctor::OnBegin()
{
	bPushDue = false;
	bPushInProgress = true;
	OnPushStateChanged.Broadcast(true);

	ExecutePush();

	if (IsRunning())
	{
		ScheduleNextPush(Interval);
		TryFinishPush();
	}
}

void UCA_BattlePhase_Contchouctor::ExecutePush()
{
	PushResults.Reset();
	Battle->PushAllBattlerInCombatInOneDirection(NextDirection, Power, PushResults);
	
	if (!IsRunning())
	{
		return;
	}
	

	for (const TPair<ACA_Battler*, FMovementResult>& Pair : PushResults)
	{
		UActorGridMovementComponent* const Comp = Pair.Key ? Pair.Key->FindComponentByClass<UActorGridMovementComponent>() : nullptr;
		if (!Comp || !Comp->IsMoving() || PendingMovements.Contains(Comp))
		{
			continue;
		}

		PendingMovements.Add(Comp, Comp->OnMovementFinished.AddUObject(this, &UCA_BattlePhase_Contchouctor::InternalPushMovementFinished, TWeakObjectPtr(Comp)));
	}
}

void UCA_BattlePhase_Contchouctor::ScheduleNextPush(const FBattlePhasePushTiming& Timing)
{
	CyclesUntilNextPush = RollCycles(Timing);
	NextDirection = PickNextDirection();
	OnNextPushScheduled.Broadcast(NextDirection, CyclesUntilNextPush);
}

int32 UCA_BattlePhase_Contchouctor::RollCycles(const FBattlePhasePushTiming& Timing) const
{
	const int32 MinRounds = FMath::Max(Timing.MinCycles, 1);
	const int32 MaxRounds = FMath::Max(Timing.MaxCycles, MinRounds);

	switch (Timing.TimingMode)
	{
		case EBattlePhasePushTimingMode::Fixed:
			return MinRounds;

		case EBattlePhasePushTimingMode::Range:
			return RandomStream.RandRange(MinRounds, MaxRounds);

		case EBattlePhasePushTimingMode::ChancePerCycle:
		{
			int32 Rounds = MinRounds;
			while (Rounds < MaxRounds && RandomStream.FRand() >= Timing.ChancePerCycle)
			{
				++Rounds;
			}
			return Rounds;
		}

		default:
			ensureMsgf(false, TEXT("%s::RollCycles(): Unknown Push Timing Mode."), *GetNameSafe(this));
			return MinRounds;
	}
}

FIntPoint UCA_BattlePhase_Contchouctor::PickNextDirection()
{
	const int32 Num = Directions.Num();

	switch (DirectionMode)
	{
		case EBattlePhasePushDirectionMode::Fixed:
			return Directions[0];

		case EBattlePhasePushDirectionMode::Sequence:
		{
			const FIntPoint Direction = Directions[SequenceIndex];
			SequenceIndex = (SequenceIndex + 1) % Num;
			return Direction;
		}

		case EBattlePhasePushDirectionMode::Random:
			return Directions[RandomStream.RandRange(0, Num - 1)];

		case EBattlePhasePushDirectionMode::RandomNoRepeat:
		{
			if (AvailableIndices.IsEmpty())
			{
				for (int32 Index = 0; Index < Num; ++Index)
				{
					AvailableIndices.Add(Index);
				}
			}
			const int32 Slot = RandomStream.RandRange(0, AvailableIndices.Num() - 1);
			const int32 Index = AvailableIndices[Slot];
			AvailableIndices.RemoveAtSwap(Slot);
			return Directions[Index];
		}

		default:
			ensureMsgf(false, TEXT("%s::PickNextDirection(): Unknown Push Direction Mode."), *GetNameSafe(this));
			return Directions[0];
	}
}

void UCA_BattlePhase_Contchouctor::TryFinishPush()
{
	if (!bPushInProgress || !PendingMovements.IsEmpty())
	{
		return;
	}
	
	bPushInProgress = false;
	OnAllBattlersPushed.Broadcast(NextDirection, PushResults);
	OnPushStateChanged.Broadcast(false);
	Finish();
}

void UCA_BattlePhase_Contchouctor::InternalPushMovementFinished(bool bCompleted, TWeakObjectPtr<UActorGridMovementComponent> Comp)
{
	FDelegateHandle Handle;
	if (!PendingMovements.RemoveAndCopyValue(Comp, Handle))
	{
		return;
	}

	if (UActorGridMovementComponent* const Movement = Comp.Get())
	{
		Movement->OnMovementFinished.Remove(Handle);
	}

	TryFinishPush();
}

void UCA_BattlePhase_Contchouctor::Shutdown()
{
	for (const TPair<TWeakObjectPtr<UActorGridMovementComponent>, FDelegateHandle>& Pair : PendingMovements)
	{
		if (UActorGridMovementComponent* const Movement = Pair.Key.Get())
		{
			Movement->OnMovementFinished.Remove(Pair.Value);
		}
	}
	PendingMovements.Reset();
	bPushDue = false;
	bPushInProgress = false;
	CyclesUntilNextPush = INDEX_NONE;
	Super::Shutdown();
}
