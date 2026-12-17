// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/DataAsset.h"
#include "CA_CameraConfiguration.generated.h"

/** Direction presets the camera can be rotated toward. */
UENUM(BlueprintType)
enum class ECA_CameraAngleDirection : uint8 {
	Left UMETA(DisplayName = "Left"),
	Right UMETA(DisplayName = "Right"),
	Up UMETA(DisplayName = "Up"),
	Down UMETA(DisplayName = "Down"),
	/** Default neutral view. */
	Center UMETA(DisplayName = "Center"),
	/** No direction / invalid value. */
	None UMETA(DisplayName = "None")
};

/**
 * Camera orbit angles associated with one direction (see ECA_CameraAngleDirection).
 * Stored in UCA_CameraConfiguration::AngleDirectionPresets.
 */
USTRUCT(BlueprintType, DisplayName = "Camera Angle Preset", meta = (ToolTip = "Camera orbit angles (elevation and yaw) associated with one direction."))
struct FCA_CameraAnglePreset
{
	GENERATED_BODY()

	FCA_CameraAnglePreset() = default;

	FCA_CameraAnglePreset(float InElevation, float InYaw)
		: Elevation(InElevation), Yaw(InYaw)
	{
	}

	/** Vertical angle of the camera orbit, in degrees (1 to 90). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "-90", ClampMax = "90.0", Units = "Degrees", ToolTip = "Vertical angle of the camera orbit, in degrees (1 to 90)."))
	float Elevation = -35.f;

	/** Horizontal angle of the camera orbit, in degrees (-180 to 180). */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "-180.0", ClampMax = "180.0", Units = "Degrees", ToolTip = "Horizontal angle of the camera orbit, in degrees (-180 to 180)."))
	float Yaw = 0.f;
};


/**
 * Data asset holding the setup of a Run Camera (see ACA_RunCamera):
 * spring arm settings, angle presets, transition speed and lens settings.
 */
UCLASS(DisplayName="Camera Configuration", Category=Camera, meta = (ToolTip = "Setup of a Run Camera: spring arm, angle presets, transition speed and lens."))
class CHASSEURAURORE_API UCA_CameraConfiguration : public UDataAsset
{
	GENERATED_BODY()
		
	UCA_CameraConfiguration(const FObjectInitializer& ObjectInitializer);
	
public:
    /** Distance between the pawn and the camera. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | SpringArm", meta = (ClampMin = "0.0", ToolTip = "Distance between the pawn and the camera."))
    float ArmLength = 800.f;

    /** If true, the spring arm shortens when geometry is between the pawn and the camera. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | SpringArm", meta = (ToolTip = "If true, the spring arm shortens when geometry is between the pawn and the camera."))
    bool bDoCollisionTest = false;

    /** If true, the arm rotation is in world space and ignores the pawn's rotation. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | SpringArm", meta = (ToolTip = "If true, the arm rotation is in world space and ignores the pawn's rotation."))
    bool bUseAbsoluteRotation = true;
    
    /** Angles (elevation / yaw) to use for each direction. */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | Angle", meta = (ToolTip = "Angles (elevation / yaw) to use for each direction."))
    TMap<ECA_CameraAngleDirection, FCA_CameraAnglePreset> AngleDirectionPresets;
    
    /** Direction the camera starts in. */
    UPROPERTY(EditDefaultsOnly, Category = "Camera | Angle", meta = (ToolTip = "Direction the camera starts in."))
    ECA_CameraAngleDirection DefaultAngleDirectionPreset = ECA_CameraAngleDirection::Center;
    
    /** Interpolation speed when moving between presets (higher = faster). */
    UPROPERTY(EditDefaultsOnly, Category = "Camera | Angle", meta = (ClampMin = "0.0", ToolTip = "Interpolation speed when moving between presets (higher = faster)."))
    float TransitionSpeed = 8.f;

    /** Horizontal field of view of the camera, in degrees (5 to 170). */
    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera | Lens", meta = (ClampMin = "5.0", ClampMax = "170.0", ToolTip = "Horizontal field of view of the camera, in degrees (5 to 170)."))
    float FieldOfView = 90.f;
};
