// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "CA_Room.generated.h"

class UCameraComponent;

/**
 * Base class for a room of the game.
 * Abstract: concrete rooms are Blueprint subclasses that provide the room's content.
 * Exposes a pivot point that the camera (see ACA_RunCamera) can use to film the room.
 */
UCLASS(Abstract, DisplayName="Room", meta=(ToolTip="Instance of a Room that is defined by his definition."))
class CHASSEURAURORE_API ACA_Room : public AActor
{
	GENERATED_BODY()

public:
	ACA_Room();
	
	virtual void Tick(float DeltaTime) override;
	virtual void OnConstruction(const FTransform& Transform) override;
	
	/** Returns the point the camera is centered on to film this room. */
	UFUNCTION(BlueprintPure, Category="Room")
	const USceneComponent* GetPivot() const { return CameraPivot; }

protected:
	virtual void BeginPlay() override;
	
	UPROPERTY(VisibleAnywhere, Category="Room")
	TObjectPtr<USceneComponent> Root;
	
	/** Parent of every visual mesh of the room. */
	UPROPERTY(VisibleAnywhere, Category="Room")
	TObjectPtr<USceneComponent> Visuals;
	
	/** Scene component marking the point the camera orbits around / looks at. */
	UPROPERTY(VisibleAnywhere, Category="Room", meta=(ToolTip="Scene component marking the point the camera orbits around / looks at."))
	TObjectPtr<USceneComponent> CameraPivot;
	
	/** If true, the camera pivot is automatically placed at the center of the bounds. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category="Room")
	bool bCenterPivotOnBounds = true;
};
