// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_CameraConfiguration.h"
#include "InputActionValue.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/SpringArmComponent.h"
#include "CA_RunCamera.generated.h"


/**
 * Pawn used to film a room from a fixed point of view.
 * The player can rotate it between predefined angle presets (see ECA_CameraAngleDirection).
 * Camera parameters (distance, FOV, limits...) come from a UCA_CameraConfiguration asset.
 */
UCLASS(DisplayName="Run Camera", meta=(ToolTip="Camera used for filming a room. The player can rotating it"))
class CHASSEURAURORE_API ACA_RunCamera : public APawn
{
	GENERATED_BODY()

public:
	ACA_RunCamera();
	
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	
	/** Re-applies the camera configuration in the editor so changes are visible without PIE. */
	virtual void OnConstruction(const FTransform& Transform) override;

	/** Returns the default yaw of the camera. */
	UFUNCTION(BlueprintPure, Category="Camera")
	float GetDefaultYaw() const;
	
	UFUNCTION(BlueprintPure, Category = "Camera")
	ECA_CameraAngleDirection GetCurrentDirection() const { return CurrentDirection; }
	
	
	/**
	 * Rotates the camera toward one of the predefined angle presets.
	 * @param Direction Preset to move to.
	 * @param bInstant  If true, snaps to the preset immediately instead of interpolating.
	 */
	UFUNCTION(BlueprintCallable, Category = "Camera", meta=(ToolTip="Set the new angle direction"))
	void SetAngleDirectionPreset(ECA_CameraAngleDirection Direction, bool bInstant = false);

	/**
	 * Apply the current setup on construction.
	 */
	UFUNCTION()
	void ApplyDefaultSetup();
	
	void OnCameraDirectionInput(const FInputActionValue& Value);
	void OnCameraDirectionReleased();
protected:
	/** Holds the camera at a distance from the pawn and drives its orbit rotation (yaw / elevation). */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
	    meta = (ToolTip = "Holds the camera at a distance from the pawn and drives its orbit rotation (yaw / elevation)."))
	TObjectPtr<USpringArmComponent> SpringArmComponent;

	/** The actual camera, attached at the end of the spring arm. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly,
	    meta = (ToolTip = "The actual camera, attached at the end of the spring arm."))
	TObjectPtr<UCameraComponent> CameraComponent;

	/**
	 * Data asset defining the camera setup (presets, arm length, FOV, transition speed...).
	 * When set, it overrides the local values below, which are greyed out.
	 */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera", DisplayName = "Camera | Configuration",
	    meta = (ToolTip = "Data asset defining the camera setup (presets, arm length, FOV, transition speed...). When set, it overrides the local values below, which are greyed out."))
	TObjectPtr<const UCA_CameraConfiguration> CameraConfiguration;

	/** Distance between the pawn and the camera. Greyed out when a Camera Configuration is set. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | SpringArm",
	    meta = (EditCondition = "CameraConfiguration == nullptr", ClampMin = "0.0",
	            ToolTip = "Distance between the pawn and the camera. Ignored when a Camera Configuration is set."))
	float ArmLength = 800.f;

	/** If true, the spring arm shortens when geometry is between the pawn and the camera. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | SpringArm",
	    meta = (EditCondition = "CameraConfiguration == nullptr",
	            ToolTip = "If true, the spring arm shortens when geometry is between the pawn and the camera. Ignored when a Camera Configuration is set."))
	bool bDoCollisionTest = false;

	/** If true, the arm rotation is in world space and ignores the pawn's rotation. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | SpringArm",
	    meta = (EditCondition = "CameraConfiguration == nullptr",
	            ToolTip = "If true, the arm rotation is in world space and ignores the pawn's rotation. Ignored when a Camera Configuration is set."))
	bool bUseAbsoluteRotation = true;

	/** Angles (elevation / yaw) to use for each direction. Default: Center at -35° elevation. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | Angle",
	    meta = (EditCondition = "CameraConfiguration == nullptr",
	            ToolTip = "Angles (elevation / yaw) to use for each direction. Ignored when a Camera Configuration is set."))
	TMap<ECA_CameraAngleDirection, FCA_CameraAnglePreset> AngleDirectionPresets =
	{
	    { ECA_CameraAngleDirection::Center, FCA_CameraAnglePreset{ -35.f, 0.f } },
	};

	/** Direction the camera starts in. */
	UPROPERTY(EditAnywhere, Category = "Camera | Angle",
	    meta = (EditCondition = "CameraConfiguration == nullptr",
	            ToolTip = "Direction the camera starts in. Ignored when a Camera Configuration is set."))
	ECA_CameraAngleDirection DefaultAngleDirectionPreset = ECA_CameraAngleDirection::Center;

	/** Interpolation speed when moving between presets (higher = faster). */
	UPROPERTY(EditAnywhere, Category = "Camera | Angle",
	    meta = (EditCondition = "CameraConfiguration == nullptr", ClampMin = "0.0",
	            ToolTip = "Interpolation speed when moving between presets (higher = faster). Ignored when a Camera Configuration is set."))
	float TransitionSpeed = 8.f;

	/** Horizontal field of view of the camera, in degrees (5 to 170). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | Lens",
	    meta = (EditCondition = "CameraConfiguration == nullptr", ClampMin = "5.0", ClampMax = "170.0",
	            ToolTip = "Horizontal field of view of the camera, in degrees (5 to 170). Ignored when a Camera Configuration is set."))
	float FieldOfView = 90.f;
	

private:

	
	/**
	 * Pushes the values from CameraConfiguration onto the spring arm and camera components.
	 * @return false if no configuration is set or it is invalid.
	*/
	bool ApplyCameraConfiguration();
	

	
	/** Applies CurrentYaw / CurrentElevation to the spring arm rotation. */
	void ApplyRotation() const;
	
	/**
	 * Sets TargetYaw / TargetElevation from the given preset.
	 * If bInstant is true, Current values are set to the target right away (no interpolation in Tick).
	*/
	void StartAngleTransition(ECA_CameraAngleDirection Direction, bool bInstant);
	
	/** Preset the camera is currently in or moving toward. */
	ECA_CameraAngleDirection CurrentDirection;

	/** Current pitch of the camera orbit, in degrees (interpolated toward TargetElevation). */
	float CurrentElevation = 35.f;

	/** Current yaw of the camera orbit, in degrees (interpolated toward TargetYaw). */
	float CurrentYaw = 0.f;

	/** Elevation (degrees) we are transitioning toward. */
	float TargetElevation = 35.f;

	/** Yaw (degrees) we are transitioning toward. */
	float TargetYaw = 0.f;
};
