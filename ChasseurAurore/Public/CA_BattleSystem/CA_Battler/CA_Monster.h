// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Battler.h"
#include "CA_BattleSystem/CA_AISystem/CA_AITypes.h"
#include "CA_Monster.generated.h"

class UCA_AIProfile;
class UCA_AIBrain;
class UWidgetComponent;
class UCA_MonsterVM;
class UCA_Battle;

UCLASS()
class CHASSEURAURORE_API ACA_Monster : public ACA_Battler
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	ACA_Monster();
	
	UFUNCTION(BlueprintCallable)
	void AddOrSubstractTurn(int NewValue);
	
	UFUNCTION(BlueprintCallable)
	void SetCurrentTurnBeforeAction(int32 NewValue);
	
	UFUNCTION(BlueprintPure)
	int32 GetCurrentTurnBeforeAction() const { return CurrentTurnBeforeAction; }
	
	UFUNCTION(BlueprintPure)
	UCA_MonsterVM* GetTurnVM() const { return TurnVM; }
	
	void TickTurnCountDown() { AddOrSubstractTurn(-1); }
	
	bool IsReadyToAct() const { return CurrentTurnBeforeAction == 0; }
	
	int32 GetTurnPriority() const { return TurnPriority; }
	
	void StartAITurn();
	
	void BindToBattle(UCA_Battle* Battle);
	void UnbindFromBattle();
	
	DECLARE_MULTICAST_DELEGATE_OneParam(FOnMonsterTurnFinished, ACA_Monster*);
	FOnMonsterTurnFinished OnMonsterTurnFinished;

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	// How much turn before he take turn
	UPROPERTY(EditAnywhere, Category = "Monster|Enemy Variables")
	int32 CurrentTurnBeforeAction = 2;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Monster|Enemy Variables")
	TObjectPtr<UWidgetComponent> TurnWidgetComponent;
	
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Monster|AI")
	TObjectPtr<UCA_AIBrain> AIBrain;
	
	UPROPERTY(EditAnywhere, Category = "Monster|AI") 
	int32 TurnPriority = 0;

private:
	void PlanNextAttack() const;
	
	UPROPERTY(Transient)
	FCA_AIContext Context;
	
	UPROPERTY(Transient)
	TObjectPtr<UCA_MonsterVM> TurnVM;
	
	void SetCountdown(int32 NewValue);
	
	void HandleAITurnFinished();

	TWeakObjectPtr<UCA_Battle> BoundBattle;
	FDelegateHandle TurnEndedHandle;
	
	// The base number of turn before this monster will take action
	UPROPERTY(EditAnywhere, Category = "Monster|Enemy Variables")
	int32 BaseTurnBeforeAction = 0;
	
};
