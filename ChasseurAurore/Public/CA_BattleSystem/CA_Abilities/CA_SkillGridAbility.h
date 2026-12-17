// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_GridAbility.h"
#include "Spell/SpellTypes.h"
#include "CA_SkillGridAbility.generated.h"

class UGridActionSpellRangeBase;


/**
 * Grid ability cast on a tile inside a range, with an optional area of effect.
 * The TargetingAction must derive from UGridActionSpellRangeBase (UGridActionSelectSpellTarget).
 */
UCLASS(Abstract)
class CHASSEURAURORE_API UCA_SkillGridAbility : public UCA_GridAbility
{
	GENERATED_BODY()

public:
	UFUNCTION(BlueprintPure, Category="Ability | Range")
	bool HasCastData() const { return bHasRangeData; }
	
	UFUNCTION(BlueprintPure, Category="Ability | Range")
	FSpellRangeData_Cast GetCastData() const;
	
	UFUNCTION(BlueprintPure, Category="Ability | Range")
	FSpellRangeData_Cast GetAoeData() const;
	
	void SetRangeData(const FSpellRangeData_Cast& InCast, bool bInIsAoe, const FSpellRangeData_Cast& InAoe, int32 InAllowedTargetRelations);
	
	virtual void EndAbility(bool bWasCancelled = false) override;
	virtual bool ValidateContext_Implementation(const FGridActionContext& Ctx) override;
	virtual void ConfigureTargeting_Implementation(UGridActionBase* Action, FGridActionContext& Ctx) override;
	virtual void ApplyCost() override;
protected:
	// TODO: Nathan Strady : Put it in a blueprint function library
	bool AreAllies(const ACA_Battler* const A, const ACA_Battler* const B) const;
	bool IsTargetAllowed(const AActor* const Target) const;
	
	UPROPERTY(Transient, BlueprintReadOnly)
	TArray<AActor*> AffectedActors;
private:
	UPROPERTY(Transient)
	FSpellRangeData_Cast CastData;
	
	UPROPERTY(Transient)
	bool bHasRangeData = false;
	
	UPROPERTY(Transient)
	FSpellRangeData_Cast AoeData;
	
	UPROPERTY(Transient)
	int32 AllowedTargetRelations = 0;
		
	bool bIsAoe = false;
	void CollectAffectedActors(const FGridActionContext& Ctx, TArray<AActor*>& OutActors) const;
	

	

};
