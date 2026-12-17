// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_Manager/CA_Controller/CA_MasterController.h"
#include "InputMappingContext.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "CA_InputSystem/CA_BaseInputComponent.h"
#include "CA_Ui/CA_Foundation/CA_PrimaryRoot.h"

ACA_MasterController::ACA_MasterController(const FObjectInitializer& ObjectInitializer) : Super(ObjectInitializer)
{
}

// Strady Nathan : Fix for the build, create the root layout if not existing.
UCA_PrimaryRoot* ACA_MasterController::GetRootLayout()
{
	if (!RootLayout && IsLocalController())
	{
		if (ensureMsgf(RootLayoutClass, TEXT("RootLayoutClass not set")))
		{
			RootLayout = CreateWidget<UCA_PrimaryRoot>(this, RootLayoutClass);
			if (RootLayout)
			{
				RootLayout->AddToViewport();
			}
		}
	}
	return RootLayout;
}

void ACA_MasterController::InitializePlayerInput(UCA_BaseInputComponent* Input)
{
	checkf(Input, TEXT("%s::InitializePlayerInput(): Input is invalid."), *GetNameSafe(this));
	
	UE_LOG(LogCAInput, Log, TEXT("%s::InitializePlayerInput(): Input component %s initialized."),
	   *GetNameSafe(this),
	   *GetNameSafe(Input));
}

bool ACA_MasterController::AddMappingContext(const UInputMappingContext* Context, int32 Priority)
{
	if (!ensureMsgf(Context, TEXT("%s::AddMappingContext(): Context is invalid."), *GetNameSafe(this)))
	{
		return false;
	}

	const ULocalPlayer* const LP = GetLocalPlayer();
	UEnhancedInputLocalPlayerSubsystem* const Subsystem = LP ? LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>() : nullptr;
	if (!Subsystem)
	{
		UE_LOG(LogCAInput, Warning, TEXT("%s::AddMappingContext(): No local player subsystem, %s not added."),
		   *GetNameSafe(this),
		   *GetNameSafe(Context));
		return false;
	}

	Subsystem->AddMappingContext(Context, Priority);
	UE_LOG(LogCAInput, Log, TEXT("%s::AddMappingContext(): %s added with priority %d."),
	   *GetNameSafe(this),
	   *GetNameSafe(Context),
	   Priority);
	return true;
}

void ACA_MasterController::RemoveMappingContext(const UInputMappingContext* Context)
{
	if (!Context)
	{
		return;
	}

	const ULocalPlayer* const LP = GetLocalPlayer();
	if (UEnhancedInputLocalPlayerSubsystem* const Subsystem = LP ? LP->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>() : nullptr)
	{
		Subsystem->RemoveMappingContext(Context);
	}
}

void ACA_MasterController::SetupInputComponent()
{
	Super::SetupInputComponent();

	UCA_BaseInputComponent* const IC = Cast<UCA_BaseInputComponent>(InputComponent);
	if (!ensureMsgf(IC, TEXT("%s::SetupInputComponent(): InputComponent (%s) is not a UCA_BaseInputComponent. Check Project Settings > Input > Default Input Component Class."),
	   *GetNameSafe(this),
	   *GetNameSafe(InputComponent)))
	{
		UE_LOG(LogCAInput, Error, TEXT("%s::SetupInputComponent(): Input setup skipped, wrong input component class (%s)."),
		   *GetNameSafe(this),
		   *GetNameSafe(InputComponent ? InputComponent->GetClass() : nullptr));
		return;
	}

	InitializePlayerInput(IC);
}


void ACA_MasterController::BeginPlay()
{
	if (!IsLocalPlayerController() || !RootLayoutClass)
	{
		return;
	}
	
	RootLayout = CreateWidget<UCA_PrimaryRoot>(this, RootLayoutClass);
	RootLayout->AddToPlayerScreen(1000);
	
	Super::BeginPlay();
}
