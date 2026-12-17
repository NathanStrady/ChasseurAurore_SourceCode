// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CA_Room.h"
#include "Engine/DataAsset.h"
#include "CA_RoomDefinition.generated.h"

/**
 * Data asset describing a room: which room class to spawn and how the camera is positioned for it.
 * Referenced by ACA_Room instances, which are defined by this asset.
 */
UCLASS(DisplayName = "Room Definition", meta=(ToolTip="Definition of the room using a room class."))
class CHASSEURAURORE_API UCA_RoomDefinition : public UPrimaryDataAsset
{
	GENERATED_BODY()
	
public:
	/** Room Blueprint class to spawn. Soft reference, so it is only loaded when needed. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room")
	TSoftClassPtr<ACA_Room> RoomClass;
	
	/** Currently not functional */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Camera")
	FVector CameraPivotOffset = FVector::ZeroVector;
};
