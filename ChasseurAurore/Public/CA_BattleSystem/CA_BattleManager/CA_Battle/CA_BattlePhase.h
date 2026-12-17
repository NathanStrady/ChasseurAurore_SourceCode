// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "UObject/Object.h"
#include "CA_BattlePhase.generated.h"

class UCA_Battle;

UENUM(BlueprintType)
enum class ECA_BattlePhase : uint8
{
	None,
	Conductor,
	Abyss,
	Player
};

UCLASS()
class CHASSEURAURORE_API UCA_BattlePhase : public UObject
{
	GENERATED_BODY()
	
public:
	virtual void Initialize(UCA_Battle* InBattle);

	/** Starts the phase. OnFinished is called exactly once, possibly synchronously. */
	void Begin(const FSimpleDelegate& OnFinished);

	/** Aborts the phase without calling OnFinished. */
	virtual void Shutdown();

	/** Called once when a new cycle starts, before any phase runs. */
	virtual void OnCycleStarted() {}
	virtual void OnCycleEnded() {}
	
	/** The battle always runs the highest priority phase that wants to run. */
	virtual bool WantsToRun() const PURE_VIRTUAL(UCA_BattlePhase::WantsToRun, return false;);

	ECA_BattlePhase GetType() const { return Type; }
	
	/** Higher runs first. */
	int32 GetPriority() const { return Priority; }
	bool IsRunning() const { return bRunning; }
	
protected:
	virtual void OnBegin() PURE_VIRTUAL(UCA_BattlePhase::OnBegin, );
	void Finish();

	UPROPERTY(Transient)
	TObjectPtr<UCA_Battle> Battle;

	ECA_BattlePhase Type = ECA_BattlePhase::None;
	int32 Priority = 0;

private:
	bool bRunning = false;
	FSimpleDelegate FinishedDelegate;
};
