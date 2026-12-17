// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ability/CA_GameAbility.h"
#include "Ability/GameAbilityDefinition.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "CA_BaseGameAbility.generated.h"


/**
 * Relation between the caster and a potential target.
 * Used as a bitmask: a skill lists every relation it is allowed to target.
 * Stored as int32 in the editor (see AllowedTargetRelations).
 */
UENUM(BlueprintType, meta=(Bitflags, UseEnumValuesAsMaskValuesInEditor="true"))
enum class ESkillTargetRelation : uint8
{
	/** No relation. Internal value, hidden in the editor. */
	None = 0 UMETA(Hidden),
	/** The caster itself. Not covered by Ally: check both for an area heal. */
	Self   = 1 << 0,
	/** A battler on the caster's side, excluding the caster. */
	Ally   = 1 << 1,
	/** A battler on the opposing side. */
	Enemy  = 1 << 2,
	/** A grid obstacle, e.g. movable/destructible props. */
	Obstacle = 1 << 3,
};
ENUM_CLASS_FLAGS(ESkillTargetRelation)

class AGridInstance;

UCLASS(Abstract)
class CHASSEURAURORE_API UCA_BaseGameAbility : public UCA_GameAbility
{
	GENERATED_BODY()
	
public:
	UFUNCTION(BlueprintPure, Category="Ability")
	ACA_Battler* GetBattler() const
	{
		if (!IsValid(OwningAbilitySystemComponent))
		{
			return nullptr;
		}

		return Cast<ACA_Battler>(
			OwningAbilitySystemComponent->GetOwner()
		);
	}

	UFUNCTION(BlueprintPure, Category="Ability")
	UCA_Battle* GetBattle() const;

	UFUNCTION(BlueprintPure, Category="Ability")
	AGridInstance* GetBattleGrid() const
	{
		const UCA_Battle* Battle = GetBattle();

		if (!IsValid(Battle))
		{
			return nullptr;
		}

		return Battle->GetContext().GetBattleGrid();
	}

	UFUNCTION(BlueprintPure, Category="Ability")
	FIntPoint GetBattlerTile() const
	{
		const ACA_Battler* Battler = GetBattler();

		if (!IsValid(Battler))
		{
			return FIntPoint::ZeroValue;
		}

		return Battler->GetIndex();
	}
	
	UFUNCTION(BlueprintPure, Category="Ability | Info")
	const UGameAbilityDefinition* GetAbilityDef() const;

	UFUNCTION(BlueprintPure, Category="Ability | Info")
	FText GetAbilityName() const { return AbilityDef ? AbilityDef->AbilityName : FText(); }

	UFUNCTION(BlueprintPure, Category="Ability | Info")
	FText GetAbilityDescription() const { return AbilityDef ? AbilityDef->AbilityDescription : FText(); }

	UFUNCTION(BlueprintPure, Category="Ability | Info")
	UTexture2D* GetAbilityIcon() const { return AbilityDef ? AbilityDef->AbilityIcon.Get() : nullptr; }
	
	UFUNCTION(BlueprintPure, Category="Ability | Info")
	bool IsConsumingActions() const { return bConsumesAction; }
	
	virtual UWorld* GetWorld() const override;
	
	virtual bool CanActivateAbility() override;
	
protected:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Ability")
	bool bConsumesAction = true;
};

