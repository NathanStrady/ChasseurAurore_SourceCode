// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_Abilities/CA_SkillGridAbility.h"
#include "Actions/Spell/GridActionSpellRangeBase.h"
#include "Grid/GridInstance.h"

void UCA_SkillGridAbility::ConfigureTargeting_Implementation(UGridActionBase* Action, FGridActionContext& Ctx)
{
	Super::ConfigureTargeting_Implementation(Action, Ctx);

	UGridActionSpellRangeBase* const RangeAction = Cast<UGridActionSpellRangeBase>(Action);
	if (!RangeAction || !HasCastData())
	{
		return;
	}
	
	RangeAction->SetRangeData(GetCastData());
	RangeAction->SetAoeData(GetAoeData());
}

void UCA_SkillGridAbility::ApplyCost()
{
	Super::ApplyCost();
}

FSpellRangeData_Cast UCA_SkillGridAbility::GetCastData() const
{
	return CastData;
}

FSpellRangeData_Cast UCA_SkillGridAbility::GetAoeData() const
{
	return bIsAoe ? AoeData : FSpellRangeData_Cast();
}

void UCA_SkillGridAbility::SetRangeData(const FSpellRangeData_Cast& InCast, bool bInIsAoe,
	const FSpellRangeData_Cast& InAoe, int32 InAllowedTargetRelations)
{
	CastData = InCast;
	bIsAoe = bInIsAoe;
	AoeData = bInIsAoe ? InAoe : FSpellRangeData_Cast();
	AllowedTargetRelations = InAllowedTargetRelations;
	bHasRangeData = true;
}

bool UCA_SkillGridAbility::ValidateContext_Implementation(const FGridActionContext& Ctx)
{
	if (!HasCastData())
	{
		return false;
	}
	
	CollectAffectedActors(Ctx, AffectedActors);
	return true;
}

bool UCA_SkillGridAbility::AreAllies(const ACA_Battler* const A, const ACA_Battler* const B) const
{
	return A->GetBattlerType().MatchesTag(B->GetBattlerType());
}

bool UCA_SkillGridAbility::IsTargetAllowed(const AActor* const Target) const
{
	const ACA_Battler* const Caster = GetBattler();
	if (!Caster || !Target || !bHasRangeData)
	{
		return false;
	}

	const ACA_Battler* const TargetBattler = Cast<ACA_Battler>(Target);

	ESkillTargetRelation Relation;
	if (!TargetBattler)
	{
		Relation = ESkillTargetRelation::Obstacle;
	}
	else if (TargetBattler == Caster)
	{
		Relation = ESkillTargetRelation::Self;
	}
	else
	{
		Relation = AreAllies(Caster, TargetBattler) ? ESkillTargetRelation::Ally : ESkillTargetRelation::Enemy;
	}

	return (AllowedTargetRelations & static_cast<int32>(Relation)) != 0;
}

void UCA_SkillGridAbility::EndAbility(bool bWasCancelled)
{
	AffectedActors.Empty();
	Super::EndAbility(bWasCancelled);
}

void UCA_SkillGridAbility::CollectAffectedActors(const FGridActionContext& Ctx, TArray<AActor*>& OutActors) const
{
	const AGridInstance* const Grid = GetBattleGrid();
	for (const auto& Target : Ctx.SelectedTiles)
	{
		const FTileData* const Data = Grid->GetGridTileMap().Find(Target);
		if (!Data) continue;
		
		AActor* Actor = Data->GetActorOnTile();
		if (Actor && IsTargetAllowed(Data->GetActorOnTile()))
		{
			OutActors.AddUnique(Data->GetActorOnTile());
		}
	}
}


