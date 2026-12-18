// Fill out your copyright notice in the Description page of Project Settings.


#include "Ability/CA_GameAbility.h"
#include "Ability/GameAbilityDefinition.h"
#include "Ability/GameAbilityCost/BaseGameAbilityCost.h"
#include "Ability/GameAbilityFragments/GameAbilityFragment.h"
#include "Ability/GameAbilityTask/GameAbilityTask.h"


UBaseGameAbilityCost* UCA_GameAbility::FindAbilityCostByClass(
	const TSubclassOf<UBaseGameAbilityCost> AbilityCostClass) const
{
	if (!AbilityCostClass)
	{
		return nullptr;
	}
	
	for (const auto& Cost : AbilityCosts)
	{
		if (Cost && Cost.IsA(AbilityCostClass))
		{
			return Cost;
		}
	}
	
	return nullptr;
}

UCA_GameAbility::UCA_GameAbility(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{}

UCA_GameAbility* UCA_GameAbility::CreateGameAbility(UObject* Outer, TSubclassOf<UCA_GameAbility> AbilityClass,
	UGameAbilityDefinition* Definition)
{
	UCA_AbilitySystemComponent* Owner = Cast<UCA_AbilitySystemComponent>(Outer);
	if (!ensure(Owner) || !Definition || !Definition->AbilityClass)
	{
		return nullptr;
	}

	UCA_GameAbility* Ability = NewObject<UCA_GameAbility>(Owner, Definition->AbilityClass);
	Ability->OwningAbilitySystemComponent = Owner;
	Ability->AbilityDef = Definition;
	
	for (const auto& Frag : Ability->AbilityDef->Fragments)
	{
		if (Frag)
		{
			Frag->OnInstanceCreated(Ability);
		}
	}
	
	return Ability;
}


bool UCA_GameAbility::CommitAbility()
{
	
	
	return true;
}

bool UCA_GameAbility::CommitAbilityCooldown()
{
	if (!CheckCooldown())
	{
		return false;
	}
	
	ApplyCooldown();
	return true;
}

bool UCA_GameAbility::CommitAbilityCost()
{
	if (!CheckCost())
	{
		return false;
	}
	
	ApplyCost();
	return true;
}

void UCA_GameAbility::CallActivateAbility(TObjectPtr<UCA_AbilitySystemComponent> Owner,
                                          const FOnAbilityEndedSignature::FDelegate* OnAbilityEndedDelegate)
{
	PreActivateAbility(Owner, OnAbilityEndedDelegate);
	ActivateAbility();
}

void UCA_GameAbility::PreActivateAbility(const TObjectPtr<UCA_AbilitySystemComponent> Owner, const FOnAbilityEndedSignature::FDelegate* OnAbilityEndedDelegate)
{
	if (Owner)
	{
		OwningAbilitySystemComponent = Owner;
	}
	
	if (OnAbilityEndedDelegate)
	{
		OnAbilityEnded.Add(*OnAbilityEndedDelegate);
	}
}

void UCA_GameAbility::ActivateAbility()
{
	bIsActive = true;
	BP_ActivateAbility();
}

bool UCA_GameAbility::CanActivateAbility()
{
	return CheckCost() && CheckCooldown();
}

void UCA_GameAbility::CancelAbility()
{
	EndAbility(true);
}

bool UCA_GameAbility::CheckCooldown()
{
	return true;
}

void UCA_GameAbility::ApplyCooldown()
{
}

bool UCA_GameAbility::CheckCost()
{
	if (AbilityCosts.IsEmpty())
	{
		return true;
	}
	
	for (const UBaseGameAbilityCost* Cost : AbilityCosts)
	{
		if (Cost && !Cost->CheckCost(this))
		{
			return false;
		}
	}
	return true;
}

void UCA_GameAbility::ApplyCost()
{
	if (AbilityCosts.IsEmpty())
	{
		return;
	}
	
	for (const UBaseGameAbilityCost* Cost : AbilityCosts)
	{
		if (Cost)
		{
			Cost->ApplyCost(this);
		}
	}
}

UGameplayTasksComponent* UCA_GameAbility::GetGameplayTasksComponent(const UGameplayTask& Task) const
{
	return OwningAbilitySystemComponent;
}

AActor* UCA_GameAbility::GetGameplayTaskOwner(const UGameplayTask* Task) const
{
	const UCA_AbilitySystemComponent* const AbilitySystemComponent = OwningAbilitySystemComponent;
	return AbilitySystemComponent ? AbilitySystemComponent->GetOwner() : nullptr;
}

AActor* UCA_GameAbility::GetGameplayTaskAvatar(const UGameplayTask* Task) const
{
	return GetGameplayTaskOwner(Task);
}

void UCA_GameAbility::OnGameplayTaskInitialized(UGameplayTask& Task)
{
	UGameAbilityTask* AbilityTask = Cast<UGameAbilityTask>(&Task);
	if (!AbilityTask)
	{
		return;
	}
	AbilityTask->SetAbilitySystemComponent(OwningAbilitySystemComponent);
	AbilityTask->SetAbility(this);
}

void UCA_GameAbility::OnGameplayTaskActivated(UGameplayTask& Task)
{
	ActiveTasks.Add(&Task);
}

void UCA_GameAbility::OnGameplayTaskDeactivated(UGameplayTask& Task)
{
	ActiveTasks.Remove(&Task);
}

void UCA_GameAbility::EndAbility(bool bWasCancelled)
{
	if (!bIsActive)
	{
		return;
	}
	
	bIsActive = false;
	BP_EndAbility(bWasCancelled);
	
	OnAbilityEnded.Broadcast(this);
	OnAbilityEnded.Clear();
}
