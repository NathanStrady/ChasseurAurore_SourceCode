// Fill out your copyright notice in the Description page of Project Settings.


#include "Components/CA_AbilitySystemComponent.h"

#include "Ability/CA_GameAbility.h"
#include "Ability/GameAbilityDefinition.h"
#include "Effects/GameEffectComponent/GameEffectComponent.h"
#include "Utils/TurnBasedBattleSystemLogs.h"


UCA_AbilitySystemComponent::UCA_AbilitySystemComponent(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
	PrimaryComponentTick.bCanEverTick = true;
}

void UCA_AbilitySystemComponent::AddSpawnedAttribute(UCA_GameAttributeSet* Attribute)
{
	if (Attribute)
	{
		Attributes.AddUnique(Attribute);
	}
}

/*
UCA_GameEffect* UCA_AbilitySystemComponent::ApplyEffectToTarget(TSubclassOf<UCA_GameEffect> GameEffect, UCA_AbilitySystemComponent* Target)
{
	if (!GameEffect || !Target)
	{
		UE_LOG(LogGameEffect, Warning, TEXT("ApplyEffectToTarget: class '%s' or target '%s' is null"),
			*GetNameSafe(GameEffect), *GetNameSafe(Target));
		return nullptr;
	}
	
	UCA_GameEffect* Effect = NewObject<UCA_GameEffect>(Target, GameEffect);
	Effect->Initialize(Target);

	if (Effect->DurationPolicy == Instant) 
	{
		Effect->ApplyEffect();
		return Effect;
	}

	Target->ActiveEffects.AddUnique(Effect);
	return Effect;
}

UCA_GameEffect* UCA_AbilitySystemComponent::ApplyEffectToSelf(TSubclassOf<UCA_GameEffect> GameEffect)
{
	UE_LOG(LogTemp, Warning, TEXT("ApplyEffectToSelf: %s called with class '%s'"),
	*GetNameSafe(this), *GetNameSafe(GameEffect));
	return ApplyEffectToTarget(GameEffect, this);
}
*/

void UCA_AbilitySystemComponent::ApplyAbilityBlockAndCancelTags(const FGameplayTagContainer& AbilityTags,
	UCA_GameAbility* RequestingAbility, const bool bEnableBlockTags, const FGameplayTagContainer& BlockTags)
{
	if (bEnableBlockTags)
	{
		BlockAbilitiesWithTags(BlockTags);
	}
	else
	{
		UnBlockAbilitiesWithTags(BlockTags);
	}
}

void UCA_AbilitySystemComponent::BlockAbilitiesWithTags(const FGameplayTagContainer& Tags)
{
	BlockedAbilityTags.UpdateTagsCount(Tags, 1);
}

void UCA_AbilitySystemComponent::UnBlockAbilitiesWithTags(const FGameplayTagContainer& Tags)
{
	BlockedAbilityTags.UpdateTagsCount(Tags, -1);
}

// TODO - Nathan STRADY : Need to be refactored
bool UCA_AbilitySystemComponent::TryActivateAbility(TSubclassOf<UCA_GameAbility> AbilityClass)
{
	UCA_GameAbility* Ability = FindAbility(AbilityClass);
	if (!Ability || Ability->bIsActive) 
		return false;     

	if (!Ability->CanActivateAbility())
	{
		ActivatableAbilities.Remove(Ability);                      
		return false;
	}

	const FOnAbilityEndedSignature::FDelegate EndedDelegate =
		FOnAbilityEndedSignature::FDelegate::CreateUObject(this, &UCA_AbilitySystemComponent::OnAbilityEnded);
	Ability->CallActivateAbility(this, &EndedDelegate);
	return true;
}

UCA_GameAbility* UCA_AbilitySystemComponent::GiveAbilityFromDefinition(UGameAbilityDefinition* Definition)
{
	return Definition ? GiveAbilityFromClass(Definition->AbilityClass, Definition) : nullptr;
}


UCA_GameAbility* UCA_AbilitySystemComponent::GiveAbilityFromClass(const TSubclassOf<UCA_GameAbility> AbilityClass,
	UGameAbilityDefinition* Definition)
{
	UCA_GameAbility* Ability = UCA_GameAbility::CreateGameAbility(this, AbilityClass, Definition);
	if (Ability)
	{
		ActivatableAbilities.Add(Ability);
	}
	return Ability;
}

bool UCA_AbilitySystemComponent::RemoveAbility(const TSubclassOf<UCA_GameAbility> AbilityToRemove)
{
	if (!AbilityToRemove)
		return false;

	UCA_GameAbility* Ability = FindAbility(AbilityToRemove);

	if (!Ability)
		return false;
	
	if (Ability->bIsActive)
		return false;

	return ActivatableAbilities.RemoveSingle(Ability) > 0;
}

UCA_GameAbility* UCA_AbilitySystemComponent::FindAbility(TSubclassOf<UCA_GameAbility> AbilityClass)
{
	if (!AbilityClass)
		return nullptr;

	for (UCA_GameAbility* Ability : ActivatableAbilities)
	{
		if (IsValid(Ability) && Ability->GetClass() == AbilityClass)
		{
			return Ability;
		}
	}

	return nullptr;
}


void UCA_AbilitySystemComponent::UpdateTagMapSingle(const FGameplayTag& Tag, int32 Delta)
{
	InternalUpdateTagMap(Tag, Delta);
}

void UCA_AbilitySystemComponent::UpdateTagMap(const FGameplayTagContainer& Tags, int32 Delta)
{
	for (const auto& Tag : Tags)
	{
		InternalUpdateTagMap(Tag, Delta);
	}
}


void UCA_AbilitySystemComponent::AddLooseGameplayTag(const FGameplayTag& Tag, int32 Count)
{
	UpdateTagMapSingle(Tag, Count);
}

void UCA_AbilitySystemComponent::AddLooseGameplayTags(const FGameplayTagContainer& Tags, int32 Count)
{
	UpdateTagMap(Tags, Count);
}

void UCA_AbilitySystemComponent::RemoveLooseGameplayTag(const FGameplayTag& Tag, int32 Count)
{
	UpdateTagMapSingle(Tag, -Count);
}

void UCA_AbilitySystemComponent::RemoveLooseGameplayTags(const FGameplayTagContainer& Tags, int32 Count)
{
	UpdateTagMap(Tags, Count);
}

void UCA_AbilitySystemComponent::SetLooseGameplayTagCount(const FGameplayTag& Tag, int32 NewCount)
{
	UpdateTagMapSingle(Tag, FMath::Max(NewCount, 0) - OwnedGameplayTagCounter.GetCount(Tag));
}

void UCA_AbilitySystemComponent::OnAbilityEnded(UCA_GameAbility* AbilityToRemove)
{
	// Nathan STRADY : Maybe will need basic implementation, if it is, don't hesitate to delete this comment.
	OnAnyAbilityEnded.Broadcast(AbilityToRemove);
}

// Called when the game starts
void UCA_AbilitySystemComponent::BeginPlay()
{
	Super::BeginPlay();
	if (DefaultStartingAttributes)
	{
		UCA_GameAttributeSet* StartingSet = NewObject<UCA_GameAttributeSet>(GetOwner(), DefaultStartingAttributes);
		AddSpawnedAttribute(StartingSet);
	}
}

UCA_GameAttributeSet* UCA_AbilitySystemComponent::GetAttributeSubobject(
	TSubclassOf<UCA_GameAttributeSet> AttributeClass) const
{
	for (UCA_GameAttributeSet* Set : Attributes)
	{
		if (Set && Set->IsA(AttributeClass))
		{
			return Set;
		}
	}
	
	return nullptr;
}


void UCA_AbilitySystemComponent::OnTurnStarted()
{
	/*
	for (auto& Effect : ActiveEffects)
	{
		if (Effect->TurnActivationPolicy == OnTurnStart)
		{
			Effect->ApplyEffect();
		}
	}
	*/
	BP_OnTurnStarted();
}

void UCA_AbilitySystemComponent::OnTurnEnded()
{
	/*
	for (auto& Effect : ActiveEffects)
	{
		if (Effect->TurnActivationPolicy == OnTurnStart)
		{
			Effect->ApplyEffect();
		}
	}
	*/
	BP_OnTurnEnded();
}

FActiveGameEffectHandle UCA_AbilitySystemComponent::ApplyGameEffectSpecToTarget(
	const FGameEffectSpec& GameEffectDef, UCA_AbilitySystemComponent* Target)
{
	FActiveGameEffectHandle ReturnHandle; 
	if (Target)
	{
		ReturnHandle = Target->ApplyGameEffectSpecToSelf(GameEffectDef);
	}
	
	return ReturnHandle;
}

FActiveGameEffectHandle UCA_AbilitySystemComponent::ApplyGameEffectToTarget(const UCA_GameEffect* GameEffect,
	UCA_AbilitySystemComponent* Target, UObject* Source)
{
	check(GameEffect);
	FGameEffectSpec Spec(GameEffect, this, Source);
	return ApplyGameEffectSpecToTarget(Spec, Target);
}

FActiveGameEffectHandle UCA_AbilitySystemComponent::ApplyGameEffectToSelf(const UCA_GameEffect* GameEffect,
UObject* Source)
{
	check(GameEffect);
	FGameEffectSpec Spec(GameEffect, this, Source);
	return ApplyGameEffectSpecToSelf(Spec);
}

FActiveGameEffectHandle UCA_AbilitySystemComponent::BP_ApplyGameEffectSpecToTarget(
	const FGameEffectHandle& GameEffectHandle, UCA_AbilitySystemComponent* Target)
{
	FActiveGameEffectHandle ReturnHandle;
	if (GameEffectHandle.IsValid() && Target)
	{
		ReturnHandle = Target->ApplyGameEffectSpecToSelf(*GameEffectHandle.Data.Get());
	}
	
	return ReturnHandle;
}

FActiveGameEffectHandle UCA_AbilitySystemComponent::BP_ApplyGameEffectToTarget(TSubclassOf<UCA_GameEffect> GameEffectClass,
                                                                               UCA_AbilitySystemComponent* Target, 
                                                                               UObject* Source)
{
	if (!GameEffectClass)
	{
		return FActiveGameEffectHandle();
	}

	const UCA_GameEffect* GameEffect = GameEffectClass->GetDefaultObject<UCA_GameEffect>();
	return ApplyGameEffectToTarget(GameEffect, Target, Source);
}

FActiveGameEffectHandle UCA_AbilitySystemComponent::BP_ApplyGameEffectToSelf(TSubclassOf<UCA_GameEffect> GameEffectClass,
UObject* Source)
{
	if (!GameEffectClass)
	{
		return FActiveGameEffectHandle();
	}

	const UCA_GameEffect* GameEffect = GameEffectClass->GetDefaultObject<UCA_GameEffect>();
	return ApplyGameEffectToSelf(GameEffect, Source);
}


FActiveGameEffectHandle UCA_AbilitySystemComponent::ApplyGameEffectSpecToSelf(const FGameEffectSpec& GameEffectDef)
{
	FActiveGameEffectHandle Handle;
	
	const UCA_GameEffect* Def = GameEffectDef.GetEffectDef();
	if (!Def || !Def->CanApplyTo(this))
	{
		return Handle;
	}
	
	if (Def->DurationPolicy == Instant)
	{
		ExecuteGameEffect(GameEffectDef);
		for (const UGameEffectComponent* Comp : Def->Components)
		{
			if (Comp)
			{
				Comp->OnGameEffectExecuted();
			}
		}
		
		return Handle;
	}
	
	FActiveGameEffectSpec& ActiveEffect = ActiveEffects.AddDefaulted_GetRef();
	ActiveEffect.Handle.Id = ++NextEffectHandleId;
	ActiveEffect.Spec = GameEffectDef;
	ActiveEffect.TurnsRemaining = GameEffectDef.DurationTurns;
	Handle = ActiveEffect.Handle;
	
	UpdateTagMap(Def->GrantedTag, 1);
	BlockAbilitiesWithTags(Def->BlockedAbilityTags);
	
	for (const UGameEffectComponent* Comp : Def->Components)
	{
		if (Comp)
		{
			Comp->OnActiveGameEffectAdded();
		}
	}
	
	
	
	for (const UGameEffectComponent* Component : Def->Components)
	{
		if (Component)
		{
			Component->OnGameEffectApplied();
		}
	}
	
	return Handle;
}

FActiveGameEffectHandle UCA_AbilitySystemComponent::BP_ApplyGameEffectSpecToSelf(
	const FGameEffectHandle& GameEffectHandle)
{
	FActiveGameEffectHandle ReturnHandle;
	if (GameEffectHandle.IsValid())
	{
		ReturnHandle = ApplyGameEffectSpecToSelf(*GameEffectHandle.Data.Get());
	}
	
	return ReturnHandle;
}

bool UCA_AbilitySystemComponent::RemoveActiveEffect(FActiveGameEffectHandle Handle)
{
	const int32 Index = ActiveEffects.IndexOfByPredicate([Handle](const FActiveGameEffectSpec& E)
	{
		return E.Handle == Handle;
	});
	
	if (Index == INDEX_NONE)
	{
		return false;
	}
	
	const FGameEffectSpec Spec = ActiveEffects[Index].Spec;
	ActiveEffects.RemoveAt(Index);
	
	if (const UCA_GameEffect* Def = Spec.GetEffectDef())
	{
		UpdateTagMap(Def->GrantedTag, -1);
		UnBlockAbilitiesWithTags(Def->BlockedAbilityTags);
		
		for (const UGameEffectComponent* Comp : Def->Components)
		{
			if (Comp)
			{
				Comp->OnActiveGameEffectRemoved();
			}
		}
	}
	return true;
}

int32 UCA_AbilitySystemComponent::RemoveActiveEffectsBySource(const UObject* Source)
{
	TArray<FActiveGameEffectHandle> ToRemove;
	for (const FActiveGameEffectSpec& E : ActiveEffects)
	{
		if (E.IsFromSource(Source))
		{
			ToRemove.Add(E.Handle);
		}
	}
	
	for (const FActiveGameEffectHandle& H : ToRemove)
	{
		RemoveActiveEffect(H);
	}
	
	return ToRemove.Num();
}

void UCA_AbilitySystemComponent::InternalUpdateTagMap(const FGameplayTag& Tag, int32 Delta)
{
	OwnedGameplayTagCounter.UpdateTagCount(Tag, Delta);
}

void UCA_AbilitySystemComponent::ExecuteGameEffect(const FGameEffectSpec& GameEffectSpec) const
{
	const UCA_GameEffect* Def = GameEffectSpec.GetEffectDef();
	if (!Def)
	{
		return;
	}
	
	const FGameAttribute& Attribute = Def->Modifier.Attribute;
	if (const FProperty* Property = Attribute.GetProperty())
	{
		UCA_GameAttributeSet* Set = GetAttributeSubobject(Attribute.GetAttributeSetClass());
		if (!Set)
		{
			UE_LOG(LogGameEffect, Warning, TEXT("%s::ExecuteGameEffect : %s has no attribute set of class %s."),
			*GetNameSafe(Def), *GetNameSafe(this), *GetNameSafe(Attribute.GetAttributeSetClass()));
		} else if (FGameAttributeStat* Stat = Attribute.GetGameAttributeStat(Set))
		{
			const float OldValue = Stat->GetCurrentValue();
			const float NewValue = Def->CalculateModifier(OldValue);
			Stat->SetCurrentValue(NewValue);
			
			UE_LOG(LogGameEffect, Log, TEXT("%s::ExecuteGameEffect : %s.%s %.2f -> %.2f"),
			   *GetNameSafe(Def), *GetNameSafe(Set), *Property->GetName(), OldValue, NewValue);
		}
	} else
	{
		UE_LOG(LogGameEffect, Warning, TEXT("%s::ExecuteGameEffect: attribute '%s' is invalid or unresolved."),
			*GetNameSafe(Def), *Attribute.AttributeName);
	}

	for (const UGameEffectComponent* Comp : Def->Components)
	{
		if (Comp)
		{
			Comp->OnGameEffectExecuted();
		}
	}
}

void UCA_AbilitySystemComponent::TickActiveEffects(ETurnEffectActivationPolicy Policy)
{
	for (int32 i = ActiveEffects.Num() - 1; i >= 0; --i)
	{
		FActiveGameEffectSpec& Active = ActiveEffects[i];
		const UCA_GameEffect* Def = Active.Spec.GetEffectDef();
		
		if (!Def)
		{
			continue;
		}
		
		ExecuteGameEffect(Active.Spec);
		if (Active.TickTurn())
		{
			RemoveActiveEffect(Active.Handle);
		}
	}
}
