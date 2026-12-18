// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/CA_AbilitySystemComponent.h"
#include "CA_GameAbility.generated.h"

class UGameAbilityFragment;
class UBaseGameAbilityCost;
class UGameAbilityDefinition;
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAbilityEndedSignature, UCA_GameAbility*);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnAbilityCancelledSignature,  UCA_GameAbility*);

class FText;
class UTexture2D;

// TODO : Implement Cooldown System.
// TODO : Rework the code for having spec and handle type of data. Do not pass any UObject abilities directly to the ASC.
UCLASS(Blueprintable)
class TURNBASEDBATTLESYSTEM_API UCA_GameAbility : public UObject, public IGameplayTaskOwnerInterface
{
	GENERATED_BODY()
	
	friend class UCA_AbilitySystemComponent;
	friend class UCA_GameAttributeSet;

public:
	UPROPERTY(BlueprintReadWrite, VisibleAnywhere)
	TObjectPtr<UCA_AbilitySystemComponent> OwningAbilitySystemComponent;
	
	UCA_GameAbility(const FObjectInitializer& ObjectInitializer);
	
	static UCA_GameAbility* CreateGameAbility(UObject* Outer, TSubclassOf<UCA_GameAbility> AbilityClass,
		UGameAbilityDefinition* Definition = nullptr);
	
	void SetCosts(const TArray<TObjectPtr<UBaseGameAbilityCost>>& InCosts) { AbilityCosts = InCosts; }
	
	UFUNCTION(BlueprintImplementableEvent, Category="Ability", meta=(DisplayName="Activate Ability"))
	void BP_ActivateAbility();
	
	UFUNCTION(BlueprintImplementableEvent, Category="Ability", meta=(DisplayName="Can Activate Ability"))
	bool BP_CanActivateAbility();
	
	UFUNCTION(BlueprintImplementableEvent, Category="Ability", meta=(DisplayName="End Ability"))
	void BP_EndAbility(bool bWasCancelled);
	
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(DisplayName="End Ability"))
	virtual void EndAbility(bool bWasCancelled = false);
	
	UFUNCTION(BlueprintPure, Category="Ability | Costs", meta=(DeterminesOutputType="FindAbilityCost"))
	UBaseGameAbilityCost* FindAbilityCostByClass(TSubclassOf<UBaseGameAbilityCost> AbilityCostClass) const;
	
	template <typename T>
	T* FindAbilityCost() const
	{
		static_assert(TIsDerivedFrom<T, UBaseGameAbilityCost>::IsDerived, "FindAbilityCost: T must derive from UBaseGameAbilityCost");
		return Cast<T>(FindAbilityCostByClass(T::StaticClass()));
	}
	
	// TODO - Nathan STRADY : Needs to be implemented with a cost and cooldown system per turns.
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(DisplayName="Commit Ability"))
	bool CommitAbility();
	
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(DisplayName="Commit Ability Cooldown"))
	bool CommitAbilityCooldown();
	
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(DisplayName="Commit Ability Cost"))
	bool CommitAbilityCost();
	
	void CallActivateAbility(TObjectPtr<UCA_AbilitySystemComponent> Owner, const FOnAbilityEndedSignature::FDelegate* OnAbilityEndedDelegate);
	virtual bool CanActivateAbility();
	virtual void CancelAbility();
	
	virtual bool CheckCooldown();
	virtual void ApplyCooldown();
	virtual bool CheckCost();
	virtual void ApplyCost();
	
	virtual UGameplayTasksComponent* GetGameplayTasksComponent(const UGameplayTask& Task) const override;
	virtual AActor* GetGameplayTaskOwner(const UGameplayTask* Task) const override;
	virtual AActor* GetGameplayTaskAvatar(const UGameplayTask* Task) const override;
	virtual void OnGameplayTaskInitialized(UGameplayTask& Task) override;
	virtual void OnGameplayTaskActivated(UGameplayTask& Task) override;
	virtual void OnGameplayTaskDeactivated(UGameplayTask& Task) override;
	
protected:
	FOnAbilityEndedSignature OnAbilityEnded;
	FOnAbilityCancelledSignature OnAbilityCancelled;
	
	UPROPERTY(Transient)
	TArray<TObjectPtr<UBaseGameAbilityCost>> AbilityCosts;

	UPROPERTY(Transient)
	TObjectPtr<UGameAbilityDefinition> AbilityDef;
private:
	UPROPERTY(Transient)
	bool bIsActive = false;
	
	UPROPERTY(Transient)
	TArray<UGameplayTask*> ActiveTasks;
	
	virtual void PreActivateAbility(const TObjectPtr<UCA_AbilitySystemComponent> Owner, const FOnAbilityEndedSignature::FDelegate* OnAbilityEndedDelegate);
	virtual void ActivateAbility();
};
