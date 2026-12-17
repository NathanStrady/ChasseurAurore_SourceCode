// Fill out your copyright notice in the Description page of Project Settings.

#include "CA_BattleSystem/CA_Abilities/CA_GameAbilityTask/CA_GameAbilityTask_WaitMovementFinished.h"
#include "GameFramework/Actor.h"

UCA_GameAbilityTask_WaitMovementFinished* UCA_GameAbilityTask_WaitMovementFinished::WaitMovementFinished(
    UCA_GameAbility* InAbility, AActor* InActor, const FName TaskInstanceName)
{
    UCA_GameAbilityTask_WaitMovementFinished* MyObj =
        NewAbilityTask<UCA_GameAbilityTask_WaitMovementFinished>(InAbility, TaskInstanceName);

    MyObj->Actors.Add(InActor);
    return MyObj;
}

UCA_GameAbilityTask_WaitMovementFinished* UCA_GameAbilityTask_WaitMovementFinished::WaitMovementsFinished(
    UCA_GameAbility* InAbility, const TArray<AActor*>& InActors, const FName TaskInstanceName)
{
    UCA_GameAbilityTask_WaitMovementFinished* MyObj =
        NewAbilityTask<UCA_GameAbilityTask_WaitMovementFinished>(InAbility, TaskInstanceName);

    for (AActor* const Actor : InActors)
    {
        MyObj->Actors.Add(Actor);
    }
    return MyObj;
}

void UCA_GameAbilityTask_WaitMovementFinished::Activate()
{
    Super::Activate();

    for (const TWeakObjectPtr<AActor>& Actor : Actors)
    {
        UActorGridMovementComponent* const Comp =
            Actor.IsValid() ? Actor->FindComponentByClass<UActorGridMovementComponent>() : nullptr;
        
        if (!Comp || !Comp->IsMoving() || Waiting.Contains(Comp))
        {
            continue;
        }

        const TWeakObjectPtr<UActorGridMovementComponent> WeakComp(Comp);
        const FDelegateHandle Handle = Comp->OnMovementFinished.AddWeakLambda(this,
            [this, WeakComp](const bool bCompleted)
            {
                InternalMovementFinished(WeakComp, bCompleted);
            });
        Waiting.Add(WeakComp, Handle);
    }

    if (Waiting.IsEmpty())
    {
        Complete();
    }
}

void UCA_GameAbilityTask_WaitMovementFinished::InternalMovementFinished(
    const TWeakObjectPtr<UActorGridMovementComponent> WeakComp, const bool bCompleted)
{
    if (bFinished)
    {
        return;
    }

    if (!bCompleted)
    {
        bAnyCancelled = true;
    }


    if (const FDelegateHandle* const Handle = Waiting.Find(WeakComp))
    {
        if (UActorGridMovementComponent* const Comp = WeakComp.Get())
        {
            Comp->OnMovementFinished.Remove(*Handle);
        }
        Waiting.Remove(WeakComp);
    }

    if (Waiting.IsEmpty())
    {
        Complete();
    }
}

void UCA_GameAbilityTask_WaitMovementFinished::Complete()
{
    bFinished = true;

    if (bAnyCancelled)
    {
        OnCancelled.Broadcast();
    }
    else
    {
        OnFinished.Broadcast();
    }

    EndTask();
}

void UCA_GameAbilityTask_WaitMovementFinished::OnDestroy(const bool bInOwnerFinished)
{
    for (const TPair<TWeakObjectPtr<UActorGridMovementComponent>, FDelegateHandle>& Pair : Waiting)
    {
        if (UActorGridMovementComponent* const Comp = Pair.Key.Get())
        {
            Comp->OnMovementFinished.Remove(Pair.Value);
        }
    }
    Waiting.Reset();
    
    if (!bFinished)
    {
        bFinished = true;
        OnCancelled.Broadcast();
    }

    Super::OnDestroy(bInOwnerFinished);
}