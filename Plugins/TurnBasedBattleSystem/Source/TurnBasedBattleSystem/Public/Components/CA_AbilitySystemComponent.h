// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameplayTagAssetInterface.h"
#include "GameplayTasksComponent.h"
#include "Attributes/CA_GameAttributeSet.h"
#include "Components/ActorComponent.h"
#include "Effects/CA_GameEffect.h"
#include "GameplayTags/GameplayTagCounter.h"
#include "CA_AbilitySystemComponent.generated.h"

class UGameAbilityDefinition;
DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAbilitiesChanged);

// TODO : Rework to pass all the active effects with struct that contain it (Spec and Handle).
class UCA_GameAbility;

DECLARE_MULTICAST_DELEGATE_OneParam(FOnAnyAbilityEnded, UCA_GameAbility*);

UCLASS(ClassGroup=TurnBasedAbilitySystem, HideCategories=(Object, LOD, Lighting, Transform, Sockets, TextureStreaming), meta=(BlueprintSpawnableComponent), EditInlineNew)
class TURNBASEDBATTLESYSTEM_API UCA_AbilitySystemComponent : public UGameplayTasksComponent, public IGameplayTagAssetInterface
{
	GENERATED_BODY()

public:	
	UCA_AbilitySystemComponent(const FObjectInitializer& ObjectInitializer);
	virtual void BeginPlay() override;
	
	UCA_GameAttributeSet* GetAttributeSubobject(TSubclassOf<UCA_GameAttributeSet> AttributeClass) const;
	void AddSpawnedAttribute(UCA_GameAttributeSet* Attribute);
	
	template<typename T>
	T* GetSet() const
	{
		return static_cast<T*>(GetAttributeSubobject(T::StaticClass()));
	}
	
	template<typename T>
	const T* AddSet()
	{
		static_assert(TIsDerivedFrom<T, UCA_GameAttributeSet>::IsDerived,
			"CA_AbilitySystemComponent::AddSet() : T must derive from UCA_GameAttributeSet");
		
		if (const T* const Existing = GetSet<T>())
		{
			return Existing;
		}
		
		T* const NewSet = NewObject<T>(GetOwner());
		Attributes.Add(NewSet);
		return NewSet;
	}
	
	void OnTurnStarted();
	void OnTurnEnded();
	
	// ------------------------------------------
	// Game Effects
	// ------------------------------------------
	
	virtual FActiveGameEffectHandle ApplyGameEffectSpecToTarget(const FGameEffectSpec& GameEffectDef, UCA_AbilitySystemComponent* Target);
	virtual FActiveGameEffectHandle ApplyGameEffectToTarget(const UCA_GameEffect* GameEffect, UCA_AbilitySystemComponent* Target,UObject* Source = nullptr);
	
	UFUNCTION(BlueprintCallable, Category=GameEffects, meta = (DisplayName="ApplyGameEffectToTarget"))
	FActiveGameEffectHandle BP_ApplyGameEffectSpecToTarget(const FGameEffectHandle& GameEffectHandle, UCA_AbilitySystemComponent* Target);
	
	UFUNCTION(BlueprintCallable, Category = "GameEffect", meta = (DisplayName="ApplyGameEffectToTarget"))
	FActiveGameEffectHandle BP_ApplyGameEffectToTarget(TSubclassOf<UCA_GameEffect> GameEffectClass,
		UCA_AbilitySystemComponent* Target, UObject* Source = nullptr);
	
	virtual FActiveGameEffectHandle ApplyGameEffectSpecToSelf(const FGameEffectSpec& GameEffectDef);
	virtual FActiveGameEffectHandle ApplyGameEffectToSelf(const UCA_GameEffect* GameEffect, UObject* Source = nullptr);
	
	UFUNCTION(BlueprintCallable, Category = "GameEffect",  meta = (DisplayName="ApplyGameEffectToSelf"))
	FActiveGameEffectHandle BP_ApplyGameEffectToSelf(TSubclassOf<UCA_GameEffect> GameEffectClass, UObject* Source = nullptr);
	
	UFUNCTION(BlueprintCallable, Category=GameEffects, meta = (DisplayName="ApplyGameEffectToSelf"))
	FActiveGameEffectHandle BP_ApplyGameEffectSpecToSelf(const FGameEffectHandle& GameEffectHandle);
	
	
	UFUNCTION(BlueprintCallable, Category=GameEffects)
	bool RemoveActiveEffect(FActiveGameEffectHandle Handle);
	
	UFUNCTION(BlueprintCallable, Category=GameEffects)
	int32 RemoveActiveEffectsBySource(const UObject* Source);

	
	virtual void ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags, UCA_GameAbility* RequestingAbility, const bool bEnableBlockTags,  const FGameplayTagContainer& BlockTags);
	
	void BlockAbilitiesWithTags(const FGameplayTagContainer& Tags);
	void UnBlockAbilitiesWithTags(const FGameplayTagContainer& Tags);
	
	UFUNCTION(BlueprintCallable, Category="Ability")
	bool TryActivateAbility(TSubclassOf<UCA_GameAbility> AbilityClass);
	
	// Nathan Strady : Temporary, will be reimplemented.
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(DisplayName="Give Ability (Definition)"))
	UCA_GameAbility* GiveAbilityFromDefinition(UGameAbilityDefinition* Definition);
	
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(DisplayName="Give Ability From Class", AdvancedDisplay="Definition"))
	UCA_GameAbility* GiveAbilityFromClass(TSubclassOf<UCA_GameAbility> AbilityClass, UGameAbilityDefinition* Definition = nullptr);
	
	UCA_GameAbility* GiveAbility(UGameAbilityDefinition* Definition) { return GiveAbilityFromDefinition(Definition); }
	UCA_GameAbility* GiveAbility(TSubclassOf<UCA_GameAbility> AbilityClass) { return GiveAbilityFromClass(AbilityClass); }
	
	// Nathan Strady : Temporary, will be reimplemented.
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(ToolTip="DEPRECATED: temporary, will be reimplemented."))
	bool RemoveAbility(const TSubclassOf<UCA_GameAbility> AbilityToRemove);
	
	UFUNCTION(BlueprintCallable, Category="Ability", meta=(ToolTip="DEPRECATED: temporary, will be reimplemented."))
	UCA_GameAbility* FindAbility(TSubclassOf<UCA_GameAbility> AbilityClass);
	
	inline bool HasMatchingGameplayTag(FGameplayTag TagToCheck) const override
	{
		return OwnedGameplayTagCounter.HasMatchingGameplayTag(TagToCheck);
	}

	inline bool HasAllMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override
	{
		return OwnedGameplayTagCounter.HasAllMatchingGameplayTags(TagContainer);
	}

	inline bool HasAnyMatchingGameplayTags(const FGameplayTagContainer& TagContainer) const override
	{
		return OwnedGameplayTagCounter.HasAnyMatchingGameplayTags(TagContainer);
	}
	
	inline void GetOwnedGameplayTags(FGameplayTagContainer& TagContainer) const override
	{
		TagContainer.Reset();
		TagContainer.AppendTags(GetOwnedGameplayTags());
	};
	
	inline const FGameplayTagContainer& GetOwnedGameplayTags() const
	{
		return OwnedGameplayTagCounter.GetTags();
	}
	
	inline void GetBlockedAbilityTags(FGameplayTagContainer& TagContainer) const
	{
		TagContainer.AppendTags(GetBlockedAbilityTags());
	}
	
	inline FGameplayTagContainer GetBlockedAbilityTags() const
	{
		return BlockedAbilityTags.GetTags();
	}
	
	inline int32 GetTagCount(const FGameplayTag TagToCheck) const
	{
		return OwnedGameplayTagCounter.GetCount(TagToCheck);
	}
	
	void UpdateTagMapSingle(const FGameplayTag& Tag, int32 Delta);
	void UpdateTagMap(const FGameplayTagContainer& Tags, int32 Delta);
	
	void AddLooseGameplayTag(const FGameplayTag& Tag, int32 Count = 1);
	void AddLooseGameplayTags(const FGameplayTagContainer& Tags, int32 Count = 1);

	void RemoveLooseGameplayTag(const FGameplayTag& Tag, int32 Count = 1);
	void RemoveLooseGameplayTags(const FGameplayTagContainer& Tags, int32 Count = 1);
	void SetLooseGameplayTagCount(const FGameplayTag& Tag, int32 NewCount);
	
	// Clément LI : Temporary testing if the ui works
	UFUNCTION(BlueprintPure, Category = "Abilities")
	const TArray<UCA_GameAbility*>& GetActivatableAbilities() const { return ActivatableAbilities; }
	
	UPROPERTY(BlueprintAssignable, Category = "Abilities")
	FOnAbilitiesChanged OnAbilitiesChanged;
	
	FOnAnyAbilityEnded OnAnyAbilityEnded;
	
protected:
	UPROPERTY(EditDefaultsOnly, Category="Attribute")
	TSubclassOf<UCA_GameAttributeSet> DefaultStartingAttributes;
	
	UFUNCTION()
	virtual void OnAbilityEnded(UCA_GameAbility* AbilityToRemove);
	
	// Nathan Strady : Temporary, will be reimplemented.
	UPROPERTY(Transient, VisibleAnywhere, Category="Attribute")
	TArray<TObjectPtr<UCA_GameAttributeSet>> Attributes;
	
	UPROPERTY(Transient)
	TArray<FActiveGameEffectSpec> ActiveEffects;
	
	// Nathan Strady : Temporary, will be reimplemented.
	UPROPERTY(Transient, meta=(DeprecatedProperty, DeprecationMessage="Temporary, will be reimplemented."))
	TArray<TObjectPtr<UCA_GameAbility>> ActivatableAbilities;
	
	FGameplayTagCounter BlockedAbilityTags;
	FGameplayTagCounter OwnedGameplayTagCounter;
	
	UFUNCTION(BlueprintImplementableEvent, Category="BattleManager")
	void BP_OnTurnStarted();
	
	UFUNCTION(BlueprintImplementableEvent, Category="BattleManager")
	void BP_OnTurnEnded();

private:
	int32 NextEffectHandleId = 0;
	
	void InternalUpdateTagMap(const FGameplayTag& Tag, int32 Delta);
	void ExecuteGameEffect(const FGameEffectSpec& GameEffectSpec) const;
	void TickActiveEffects(ETurnEffectActivationPolicy Policy);

		
};
