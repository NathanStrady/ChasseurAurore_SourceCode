// Fill out your copyright notice in the Description page of Project Settings.



#include "Ability/GameAbilityDefinition.h"
#include "Ability/GameAbilityFragments/GameAbilityFragment.h"


const UGameAbilityFragment* UGameAbilityDefinition::FindFragmentByClass(
	const TSubclassOf<UGameAbilityFragment> FragmentClass) const
{
	if (!FragmentClass)
	{
		return nullptr;
	}

	for (const UGameAbilityFragment* Fragment : Fragments)
	{
		if (Fragment && Fragment->IsA(FragmentClass))
		{
			return Fragment;
		}
	}
	return nullptr;
}
