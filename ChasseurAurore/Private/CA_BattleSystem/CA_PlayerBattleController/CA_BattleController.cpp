// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattleController.h"
#include "Actions/GridInteractionComponent.h"
#include "CA_BattleSystem/CA_Battler/CA_Battler.h"
#include "CA_BattleSystem/CA_PlayerBattleController/CA_BattlerSelectionComponent.h"
#include "CA_InputSystem/CA_BaseInputComponent.h"
#include "CA_InputSystem/CA_InputTags.h"

ACA_BattleController::ACA_BattleController(const FObjectInitializer& Initializer) : Super(Initializer)
{
	GridInteractionComponent = CreateDefaultSubobject<UGridInteractionComponent>("Grid Interaction Component"); 
	BattlerSelectionComponent = CreateDefaultSubobject<UCA_BattlerSelectionComponent>("Battler Selection Component");
}

void ACA_BattleController::InitializePlayerInput(UCA_BaseInputComponent* Input)
{
	Super::InitializePlayerInput(Input);
	
	if (!ensureMsgf(BattleInputData, TEXT("%s::InitializePlayerInput(): BattleInputData is invalid."), *GetNameSafe(this)))
	{
		return;
	}
	
	Input->BindNativeAction(BattleInputData, CA_InputTags::InputTag_GridInteraction_Confirm, ETriggerEvent::Started, this, &ACA_BattleController::Input_GridAction_DoGridAction_Pressed);
	Input->BindNativeAction(BattleInputData, CA_InputTags::InputTag_GridInteraction_Confirm, ETriggerEvent::Completed, this, &ACA_BattleController::Input_GridAction_DoGridAction_Released);
	Input->BindNativeAction(BattleInputData, CA_InputTags::InputTag_GridInteraction_Cancel, ETriggerEvent::Started, this, &ACA_BattleController::Input_GridAction_CancelAction_Pressed);
	
	Input->BindNativeAction(BattleInputData, CA_InputTags::InputTag_BattlerSelection_Cancel, ETriggerEvent::Started, this, &ACA_BattleController::Input_BattlerSelection_Cancel_Pressed);
	
	Input->BindNativeAction(BattleInputData, CA_InputTags::InputTag_Movement_Camera, ETriggerEvent::Triggered, this, &ACA_BattleController::Input_CameraMovement_Pressed);
	Input->BindNativeAction(BattleInputData, CA_InputTags::InputTag_Movement_Camera, ETriggerEvent::Completed, this, &ACA_BattleController::Input_CameraMovement_Released);
}

void ACA_BattleController::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
	if (IsLocalController())
	{
		RemoveMappingContext(BattleMappingContext);
	}

	Super::EndPlay(EndPlayReason);
}

ACA_RunCamera* ACA_BattleController::GetRunCamera() const
{
	return Cast<ACA_RunCamera>(GetPawn());
}

void ACA_BattleController::Input_GridAction_DoGridAction_Pressed()
{
	if (!ensureMsgf(GridInteractionComponent, TEXT("%s::Input_GridAction_Pressed(): GridInteractionComponent is invalid."), *GetNameSafe(this)))
	{
		return;
	}
	
	GridInteractionComponent->DoGridAction();
	GridInteractionComponent->SetHoverExecution(true);
}

void ACA_BattleController::Input_GridAction_DoGridAction_Released()
{
	if (!ensureMsgf(GridInteractionComponent, TEXT("%s::Input_GridAction_Released(): GridInteractionComponent is invalid."), *GetNameSafe(this)))
	{
		return;
	}
	GridInteractionComponent->SetHoverExecution(false);
}

void ACA_BattleController::Input_GridAction_CancelAction_Pressed()
{
	if (!ensureMsgf(GridInteractionComponent, TEXT("%s::Input_GridAction_CancelAction_Pressed(): GridInteractionComponent is invalid."), *GetNameSafe(this)))
	{
		return;
	}
	
	GridInteractionComponent->CancelSelectedAction();
}


void ACA_BattleController::Input_BattlerSelection_Cancel_Pressed()
{
	if (!ensureMsgf(BattlerSelectionComponent, TEXT("%s::Input_CancelSelectionStep(): BattlerSelectionComponent is invalid."), *GetNameSafe(this)))
	{
		return;
	}
	
	BattlerSelectionComponent->Cancel();
}

void ACA_BattleController::Input_CameraMovement_Pressed(const FInputActionValue& Value)
{
	ACA_RunCamera* const Camera = GetRunCamera();
	if (!ensureMsgf(Camera, TEXT("%s::Input_CameraMovement_Pressed(): Camera is Invalid."), *GetNameSafe(this)))
	{
		return;
	}
	Camera->OnCameraDirectionInput(Value);
}

void ACA_BattleController::Input_CameraMovement_Released()
{
	ACA_RunCamera* const Camera = GetRunCamera();
	if (!ensureMsgf(Camera, TEXT("%s::Input_CameraMovement_Pressed(): Camera is Invalid."), *GetNameSafe(this)))
	{
		return;
	}
	Camera->OnCameraDirectionReleased();
}

void ACA_BattleController::BeginPlay()
{
	Super::BeginPlay();
	if (ensureMsgf(IsValid(BattlerSelectionComponent), TEXT("%s::BeginPlay(): BattlerSelectionComponent is invalid."), *GetNameSafe(this)))
	{
		BattlerSelectionComponent->OnSelectedBattlerChanged.AddUObject(this, &ACA_BattleController::InternalSelectedBattlerChanged);
	}

	if (IsLocalController())
	{
		if (ensureMsgf(BattleMappingContext, TEXT("%s::BeginPlay(): BattleMappingContext is invalid."), *GetNameSafe(this)))
		{
			AddMappingContext(BattleMappingContext, BattleMappingPriority);
		}
	}
}

void ACA_BattleController::InternalSelectedBattlerChanged(ACA_Battler* Old, ACA_Battler* New)
{
	if (IsValid(GridInteractionComponent))
	{
		GridInteractionComponent->SetSelectedActor(New);
	}
}
