// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ability/GameAbilityTask/GameAbilityTask.h"
#include "Component/ActorGridMovementComponent.h"
#include "UObject/Object.h"
#include "CA_GameAbilityTask_WaitMovementFinished.generated.h"



DECLARE_DYNAMIC_MULTICAST_DELEGATE(FWaitMovementAlongPathDelegate);


/**
 * Waits for the grid movement of one or several actors to end.
 * Starts and cancels nothing: the movement must already be running when the task is activated.
 * Actors that don't move at that moment are not waited for.
 */
UCLASS()
class CHASSEURAURORE_API UCA_GameAbilityTask_WaitMovementFinished  : public UGameAbilityTask
{
	GENERATED_BODY()
	
public:
	UPROPERTY(BlueprintAssignable)
	FWaitMovementAlongPathDelegate OnFinished;

	UPROPERTY(BlueprintAssignable)
	FWaitMovementAlongPathDelegate OnCancelled;
	
	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks",
	   meta = (HidePin = "InAbility", DefaultToSelf = "InAbility", BlueprintInternalUseOnly = "TRUE"))
	static UCA_GameAbilityTask_WaitMovementFinished* WaitMovementFinished(
	   UCA_GameAbility* InAbility, AActor* InActor, FName TaskInstanceName);

	UFUNCTION(BlueprintCallable, Category = "Ability|Tasks",
	   meta = (HidePin = "InAbility", DefaultToSelf = "InAbility", BlueprintInternalUseOnly = "TRUE"))
	static UCA_GameAbilityTask_WaitMovementFinished* WaitMovementsFinished(
	   UCA_GameAbility* InAbility, const TArray<AActor*>& InActors, FName TaskInstanceName);

protected:
	virtual void Activate() override;
	virtual void OnDestroy(bool bInOwnerFinished) override;
	
private:
	void InternalMovementFinished(TWeakObjectPtr<UActorGridMovementComponent> WeakComp, bool bCompleted);
	void Complete();

	TArray<TWeakObjectPtr<AActor>> Actors;
	TMap<TWeakObjectPtr<UActorGridMovementComponent>, FDelegateHandle> Waiting;

	bool bAnyCancelled = false;
	bool bFinished = false;
};
