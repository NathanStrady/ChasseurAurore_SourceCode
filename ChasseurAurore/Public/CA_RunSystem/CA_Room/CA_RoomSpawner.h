// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "CA_RoomSpawner.generated.h"

class ACA_RunCamera;
class UCA_RoomDefinition;
class UChildActorComponent;
class ACA_Room;


UCLASS(Experimental, ClassGroup=(RoomTest), meta=(DisplayName="DEBUG Room Spawner", ShortTooltip="Room spawner used for debug purposes by instancing a room with his camera. (DO NOT USE IT IN PRODUCTION)"))
class CHASSEURAURORE_API ACA_RoomSpawner : public AActor
{
	GENERATED_BODY()

public:
	ACA_RoomSpawner();
	
	virtual void OnConstruction(const FTransform& Transform) override;
	
	UFUNCTION(BlueprintPure, Category = "Room")
	FRotator GetRoomRotation() const;

protected:
	UPROPERTY(EditAnywhere, Category = "Room")
	TObjectPtr<const UCA_RoomDefinition> Definition;

	UPROPERTY(Transient, BlueprintReadWrite)
	TObjectPtr<ACA_Room> SpawnedRoom;

	UPROPERTY(EditAnywhere, Category = "Room")
	TSubclassOf<ACA_RunCamera> RunCameraClass;

	UPROPERTY(Transient, BlueprintReadWrite)
	TObjectPtr<ACA_RunCamera> SpawnedCamera;

	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UChildActorComponent> RoomPreview;
	
	UPROPERTY(VisibleAnywhere, Category = "Room")
	TObjectPtr<UChildActorComponent> CameraPreview;
	
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Room",
	meta = (ToolTip = "Yaw offset applied to the room so its forward axis matches the camera's default yaw."))
	float RoomYawOffset = 90.f;

	UFUNCTION(Category = "Room")
	void SpawnRoom();
	
	UFUNCTION(Category = "Room")
	void SpawnCamera();

	UFUNCTION(Category = "Room")
	void ClearRoom();
	
	virtual void BeginPlay() override;

	
};
