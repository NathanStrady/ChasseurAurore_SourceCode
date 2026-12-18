// Copyright Epic Games, Inc. All Rights Reserved.

#include "TurnBasedBattleSystemEditor.h"

#include "Kismet2/KismetEditorUtilities.h"
#include "Modules/ModuleManager.h"
#include "Properties/GameAttributeDetails.h"

#define LOCTEXT_NAMESPACE "FTurnBasedBattleSystemEditor"

void FTurnBasedBattleSystemEditor::StartupModule()
{
	FPropertyEditorModule& PropertyModule = FModuleManager::LoadModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropertyModule.RegisterCustomPropertyTypeLayout("GameAttribute",
		FOnGetPropertyTypeCustomizationInstance::CreateStatic(&FGameAttributePropertyDetails::MakeInstance));
}

void FTurnBasedBattleSystemEditor::ShutdownModule()
{
	FPropertyEditorModule& PropertyModule = FModuleManager::GetModuleChecked<FPropertyEditorModule>("PropertyEditor");
	PropertyModule.UnregisterCustomPropertyTypeLayout("GameAttribute");
}

#undef LOCTEXT_NAMESPACE
	
IMPLEMENT_MODULE(FTurnBasedBattleSystemEditor, TurnBasedBattleSystemEditor)