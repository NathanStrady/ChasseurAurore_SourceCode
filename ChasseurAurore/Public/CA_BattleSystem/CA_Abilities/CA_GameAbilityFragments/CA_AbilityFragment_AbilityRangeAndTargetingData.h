// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Ability/GameAbilityFragments/GameAbilityFragment.h"
#include "CA_BattleSystem/CA_Abilities/CA_BaseGameAbility.h"
#include "CA_BattleSystem/CA_Abilities/CA_SkillGridAbility.h"
#include "Spell/SpellTypes.h"
#include "UObject/Object.h"
#include "CA_AbilityFragment_AbilityRangeAndTargetingData.generated.h"


UCLASS()
class CHASSEURAURORE_API UCA_AbilityFragment_AbilityRangeAndTargetingData : public UGameAbilityFragment
{
	GENERATED_BODY()

public:
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Spell | Range")
	FSpellRangeData_Cast CastRange;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Spell | Range")
	bool bIsAoe = false;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Spell | Range", meta=(EditCondition="bIsAoe", EditConditionHides))
	FSpellRangeData_Cast CastAoe;
	
	virtual void OnInstanceCreated(UCA_GameAbility* Ability) const override
	{
		if (!Ability)
		{
			return;
		}
		
		UCA_SkillGridAbility* SkillGridAbility = Cast<UCA_SkillGridAbility>(Ability);
		if (!SkillGridAbility)
		{
			return;
		}
		
		SkillGridAbility->SetRangeData(CastRange, bIsAoe, CastAoe, AllowedTargetRelations);
	}
	
protected:
	UPROPERTY(EditDefaultsOnly, Category="Target", meta=(Bitmask, BitmaskEnum="/Script/ChasseurAurore.ESkillTargetRelation"))
	int32 AllowedTargetRelations = static_cast<int32>(ESkillTargetRelation::Enemy);
};
