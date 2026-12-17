// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_InputSystem/CA_InputTags.h"

namespace CA_InputTags
{
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag, "InputTag", "Root of all input tags.")
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_GridInteraction, "InputTag.GridInteraction", "Root of the grid interaction input tags.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_GridInteraction_Confirm, "InputTag.GridInteraction.Confirm", "Executes the current grid action on the hovered tile.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_GridInteraction_Cancel, "InputTag.GridInteraction.Cancel", "Cancels the current grid action.")
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_BattlerSelection, "InputTag.BattlerSelection", "Parent tag for all battler selection input actions.")
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_BattlerSelection_Cancel, "InputTag.BattlerSelection.Cancel", "Cancels the current selection step of the battler selection.")
	
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Movement, "InputTag.Movement", "Parent tag for movement inputs");
	UE_DEFINE_GAMEPLAY_TAG_COMMENT(InputTag_Movement_Camera, "InputTag.Movement.Camera", "Camera direction input (Z/Q/S/D)");
}