// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_BattleSystem/CA_RunCamera.h"

ACA_RunCamera::ACA_RunCamera()
{
	PrimaryActorTick.bCanEverTick = true;
	
	SpringArmComponent = CreateDefaultSubobject<USpringArmComponent>("Spring Arm Component");
	CameraComponent = CreateDefaultSubobject<UCameraComponent>("CameraComponent");
	
	SpringArmComponent->SetupAttachment(RootComponent);
	SpringArmComponent->bUsePawnControlRotation = false;
	SpringArmComponent->bInheritPitch = false;
	SpringArmComponent->bInheritYaw = false;
	SpringArmComponent->bInheritRoll = false;
	SpringArmComponent->bDoCollisionTest = bDoCollisionTest;
	SpringArmComponent->bEnableCameraRotationLag = false;
	
	
	CameraComponent->SetupAttachment(SpringArmComponent);
}

void ACA_RunCamera::BeginPlay()
{
	Super::BeginPlay();
	ApplyDefaultSetup();
}

void ACA_RunCamera::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
	// Calculate interpolation between the current camera elevation and his target
	CurrentElevation = FMath::FInterpTo(CurrentElevation, TargetElevation, DeltaTime, TransitionSpeed);
	
	// Calculate interpolation between the current camera yaw and his target
	const float DeltaYaw = FMath::FindDeltaAngleDegrees(CurrentYaw, TargetYaw);
	CurrentYaw = CurrentYaw + DeltaYaw * FMath::Clamp(DeltaTime * TransitionSpeed, 0.f, 1.f);
	
	// When the target is reached, replace current elevation and yaw by the target one.
	if (FMath::IsNearlyEqual(CurrentElevation, TargetElevation, 0.05f)
		&& FMath::IsNearlyEqual(CurrentYaw, TargetYaw, 0.05f))
	{
		CurrentElevation = TargetElevation;
		CurrentYaw = TargetYaw;
		
		// Deactivate tick
		SetActorTickEnabled(false);
	}
	ApplyRotation();
}

void ACA_RunCamera::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyDefaultSetup();
}

float ACA_RunCamera::GetDefaultYaw() const
{
	const TMap<ECA_CameraAngleDirection, FCA_CameraAnglePreset>& Presets = AngleDirectionPresets;
	const ECA_CameraAngleDirection Direction = DefaultAngleDirectionPreset;
	const FCA_CameraAnglePreset* Preset = Presets.Find(Direction);
	return Preset ? Preset->Yaw : 0.f;
}

void ACA_RunCamera::SetAngleDirectionPreset(ECA_CameraAngleDirection Direction, const bool bInstant)
{
	if (Direction == CurrentDirection)
	{
		return;
	}
	
	StartAngleTransition(Direction, bInstant);
}


void ACA_RunCamera::ApplyDefaultSetup()
{
	if (CameraConfiguration)
	{
		ensureMsgf(ApplyCameraConfiguration(), TEXT("ACA_RunCamera::ApplyDefaultSetup() : ApplyCameraConfiguration() failed"));
	}

	SpringArmComponent->TargetArmLength = ArmLength;
	SpringArmComponent->bDoCollisionTest = bDoCollisionTest;
	SpringArmComponent->SetUsingAbsoluteRotation(bUseAbsoluteRotation);
	CameraComponent->SetFieldOfView(FieldOfView);
	const TMap<ECA_CameraAngleDirection, FCA_CameraAnglePreset>& Presets = AngleDirectionPresets;
	const ECA_CameraAngleDirection Direction = DefaultAngleDirectionPreset;

	if (const FCA_CameraAnglePreset* Preset = Presets.Find(Direction))
	{
		CurrentDirection = DefaultAngleDirectionPreset;
		CurrentElevation = TargetElevation = Preset->Elevation;
		CurrentYaw = TargetYaw = Preset->Yaw;
	}
	
	ApplyRotation();
}

void ACA_RunCamera::OnCameraDirectionInput(const FInputActionValue& Value)
{
	const FVector2D Axis = Value.Get<FVector2D>();

	// Presets are cardinal only: keep the dominant axis.
	ECA_CameraAngleDirection Direction = ECA_CameraAngleDirection::Center;
	if (FMath::Abs(Axis.X) >= FMath::Abs(Axis.Y))
	{
		if (Axis.X > 0.f)      Direction = ECA_CameraAngleDirection::Right;
		else if (Axis.X < 0.f) Direction = ECA_CameraAngleDirection::Left;
	}
	else
	{
		Direction = Axis.Y > 0.f ? ECA_CameraAngleDirection::Up : ECA_CameraAngleDirection::Down;
	}

	SetAngleDirectionPreset(Direction);
}

void ACA_RunCamera::OnCameraDirectionReleased()
{
	SetAngleDirectionPreset(ECA_CameraAngleDirection::Center);
}


bool ACA_RunCamera::ApplyCameraConfiguration()
{
	if (!CameraConfiguration)
	{
		UE_LOG(LogTemp, Warning, TEXT("ACA_RunCamera::ApplyCameraConfiguration() : CameraConfiguration is NULL, keep default camera settings put in the editor."));
		return false;
	}
	
	ArmLength = CameraConfiguration->ArmLength;
	bDoCollisionTest = CameraConfiguration->bDoCollisionTest;
	bUseAbsoluteRotation = CameraConfiguration->bUseAbsoluteRotation;
	AngleDirectionPresets = CameraConfiguration->AngleDirectionPresets;
	DefaultAngleDirectionPreset = CameraConfiguration->DefaultAngleDirectionPreset;
	TransitionSpeed = CameraConfiguration->TransitionSpeed;
	FieldOfView = CameraConfiguration->FieldOfView;
	return true;
}


void ACA_RunCamera::ApplyRotation() const
{
	const float Pitch = FMath::Clamp(CurrentElevation, -89.9f, 89.9f);
	SpringArmComponent->SetWorldRotation(FRotator(Pitch, CurrentYaw, 0.f));
}

void ACA_RunCamera::StartAngleTransition(ECA_CameraAngleDirection Direction, bool bInstant)
{
	const FCA_CameraAnglePreset* Preset = AngleDirectionPresets.Find(Direction);

	if (!Preset)
	{
		return;
	}

	CurrentDirection = Direction;
	TargetElevation = Preset->Elevation;
	TargetYaw = Preset->Yaw;

	if (bInstant || TransitionSpeed <= 0.f)
	{
		CurrentElevation = TargetElevation;
		CurrentYaw = TargetYaw;

		ApplyRotation();
		SetActorTickEnabled(false);
		return;
	}

	SetActorTickEnabled(true);
}




