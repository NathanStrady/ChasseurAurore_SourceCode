// Fill out your copyright notice in the Description page of Project Settings.


#include "BlueprintFactory/GameAbilityFactory.h"

#include "AssetTypeCategories.h"
#include "BlueprintEditorSettings.h"
#include "Ability/CA_GameAbility.h"
#include "BlueprintFactory/GameAbilityBlueprint.h"
#include "Kismet2/BlueprintEditorUtils.h"
#include "Kismet2/KismetEditorUtilities.h"
#include "Misc/MessageDialog.h"

#define LOCTEXT_NAMESPACE "GameAbilityFactory"

UGameAbilityFactory::UGameAbilityFactory(const FObjectInitializer& ObjectInitializer)
{
	bCreateNew = true;
	bEditAfterNew = true;
	SupportedClass = UGameAbilityBlueprint::StaticClass();
	ParentClass = UCA_GameAbility::StaticClass();
	
}

FText UGameAbilityFactory::GetDisplayName() const
{
	return INVTEXT("Game Ability Blueprint"); 
}

uint32 UGameAbilityFactory::GetMenuCategories() const
{
	return EAssetTypeCategories::Gameplay;
}


bool UGameAbilityFactory::ConfigureProperties()
{
	return Super::ConfigureProperties();
}

UObject* UGameAbilityFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags,
	UObject* Context, FFeedbackContext* Warn, FName CallingContext)
{
	check(InClass->IsChildOf(UGameAbilityBlueprint::StaticClass()));
	
	if (BlueprintType == BPTYPE_Interface)
	{
		ParentClass = UInterface::StaticClass();
	}
	
	if ((ParentClass == NULL) || !FKismetEditorUtilities::CanCreateBlueprintOfClass(ParentClass) || !ParentClass->IsChildOf(UCA_GameAbility::StaticClass()))
	{
		FFormatNamedArguments Args;
		Args.Add( TEXT("ClassName"), (ParentClass != NULL) ? FText::FromString( ParentClass->GetName() ) : LOCTEXT("Null", "(null)") );
		FMessageDialog::Open( EAppMsgType::Ok, FText::Format( LOCTEXT("CannotCreateGameplayAbilityBlueprint", "Cannot create a Gameplay Ability Blueprint based on the class '{ClassName}'."), Args ) );
		return NULL;
	} else
	{
		UGameAbilityBlueprint* NewBP = CastChecked<UGameAbilityBlueprint>(
			FKismetEditorUtilities::CreateBlueprint(ParentClass, InParent, InName, BlueprintType, UGameAbilityBlueprint::StaticClass(), UBlueprintGeneratedClass::StaticClass(), CallingContext));
		
		if (NewBP)
		{
			UGameAbilityBlueprint* AbilityBP = UGameAbilityBlueprint::FindRootGameAbilityBlueprint(NewBP);
			if (AbilityBP == NULL)
			{
				UEdGraph* NewGraph = FBlueprintEditorUtils::CreateNewGraph(
					NewBP, TEXT("GameAbilityGraph"), UEdGraph::StaticClass(), UEdGraphSchema_K2::StaticClass());

				FBlueprintEditorUtils::AddUbergraphPage(NewBP, NewGraph);
				NewBP->LastEditedDocuments.Add(NewGraph); 
				NewGraph->bAllowDeletion = false;          
			
				UBlueprintEditorSettings* Settings = GetMutableDefault<UBlueprintEditorSettings>();
				if (Settings && Settings->bSpawnDefaultBlueprintNodes)
				{
					int32 PosY = 0;
					FKismetEditorUtilities::AddDefaultEventNode(NewBP, NewGraph, FName("BP_ActivateAbility"), UCA_GameAbility::StaticClass(), PosY);
					FKismetEditorUtilities::AddDefaultEventNode(NewBP, NewGraph, FName("BP_EndAbility"), UCA_GameAbility::StaticClass(), PosY);
				}
			}

		}
		return NewBP;
	}
}

UObject* UGameAbilityFactory::FactoryCreateNew(UClass* InClass, UObject* InParent, FName InName, EObjectFlags Flags,
	UObject* Context, FFeedbackContext* Warn)
{
	return FactoryCreateNew(InClass, InParent, InName, Flags, Context, Warn, NAME_None);
}

#undef LOCTEXT_NAMESPACE