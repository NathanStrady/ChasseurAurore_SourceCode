// Fill out your copyright notice in the Description page of Project Settings.


#include "BlueprintFactory/GameAbilityBlueprint.h"

UGameAbilityBlueprint* UGameAbilityBlueprint::FindRootGameAbilityBlueprint(UGameAbilityBlueprint* DerivedBlueprint)
{
	UGameAbilityBlueprint* Parent = NULL;
	
	for (UClass* ParentClass = DerivedBlueprint->ParentClass; ParentClass != UObject::StaticClass(); ParentClass = ParentClass->GetSuperClass())
	{
		if (UGameAbilityBlueprint* TestBP = Cast<UGameAbilityBlueprint>(ParentClass->ClassGeneratedBy))
		{
			Parent = TestBP;
		}
	}
	
	return Parent;
}
