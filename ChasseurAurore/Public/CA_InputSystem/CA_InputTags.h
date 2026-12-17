// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "NativeGameplayTags.h"

namespace CA_InputTags
{
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag)
	
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_GridInteraction)
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_GridInteraction_Confirm)
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_GridInteraction_Cancel)
	
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_BattlerSelection)
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_BattlerSelection_Cancel)
	
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Movement)
	CHASSEURAURORE_API UE_DECLARE_GAMEPLAY_TAG_EXTERN(InputTag_Movement_Camera)
}