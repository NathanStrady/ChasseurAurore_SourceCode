// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_RunSystem/CA_Room/CA_RoomSpawner.h"

#include "CA_BattleSystem/CA_RunCamera.h"
#include "Engine/World.h"
#include "CA_RunSystem/CA_Room/CA_RoomDefinition.h"

ACA_RoomSpawner::ACA_RoomSpawner()
{
	PrimaryActorTick.bCanEverTick = true;
	
	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	SetRootComponent(Root);

	RoomPreview = CreateDefaultSubobject<UChildActorComponent>(TEXT("RoomPreview"));
	RoomPreview->SetupAttachment(Root);

	CameraPreview = CreateDefaultSubobject<UChildActorComponent>(TEXT("CameraPreview"));
	CameraPreview->SetupAttachment(Root);
}


void ACA_RoomSpawner::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (GetWorld() && GetWorld()->IsGameWorld())
	{
		return;
	}

	UClass* RoomClass = Definition ? Definition->RoomClass.LoadSynchronous() : nullptr;
	const FRotator RoomRotation = GetRoomRotation();

	RoomPreview->SetWorldLocationAndRotation(GetActorLocation(), RoomRotation);
	RoomPreview->SetChildActorClass(RoomClass);
	RoomPreview->CreateChildActor();
	
	const ACA_Room* Room = Cast<ACA_Room>(RoomPreview->GetChildActor());
	const USceneComponent* Pivot = Room ? Room->GetPivot() : nullptr;
	if (Pivot && RunCameraClass)
	{
		CameraPreview->SetChildActorClass(RunCameraClass);
		CameraPreview->SetWorldLocation(Pivot->GetComponentLocation());
		CameraPreview->SetWorldRotation(FRotator(0.f, GetActorRotation().Yaw, 0.f));
		CameraPreview->CreateChildActor();

		if (ACA_RunCamera* PreviewCamera = Cast<ACA_RunCamera>(CameraPreview->GetChildActor()))
		{
			PreviewCamera->ApplyDefaultSetup();
		}
	}
	else
	{
		CameraPreview->SetChildActorClass(nullptr);
		CameraPreview->CreateChildActor();
	}
}


FRotator ACA_RoomSpawner::GetRoomRotation() const
{
	if (!RunCameraClass)
	{
		return FRotator(0.f, GetActorRotation().Yaw, 0.f);
	}

	const ACA_RunCamera* CameraCDO = GetDefault<ACA_RunCamera>(RunCameraClass);
	return FRotator(0.f, GetActorRotation().Yaw + CameraCDO->GetDefaultYaw() + RoomYawOffset, 0.f);
}

void ACA_RoomSpawner::SpawnRoom()
{
	ClearRoom();

	UClass* RoomClass = Definition ? Definition->RoomClass.LoadSynchronous() : nullptr;
	if (!RoomClass) { return; }

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	const FTransform RoomTransform(GetRoomRotation(), GetActorLocation());
	SpawnedRoom = GetWorld()->SpawnActor<ACA_Room>(RoomClass, RoomTransform, Params);
	if (SpawnedRoom)
	{
		SpawnedRoom->AttachToActor(this, FAttachmentTransformRules::KeepWorldTransform);
	}
}

void ACA_RoomSpawner::SpawnCamera()
{
	if (!SpawnedRoom || !RunCameraClass)
	{
		return;
	}

	const USceneComponent* Pivot = SpawnedRoom->GetPivot();
	if (!Pivot)
	{
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	Params.Owner = this;

	SpawnedCamera = GetWorld()->SpawnActor<ACA_RunCamera>(
		RunCameraClass,
		Pivot->GetComponentLocation(),
		FRotator::ZeroRotator,
		Params);
}

void ACA_RoomSpawner::ClearRoom()
{
	if (SpawnedRoom)
	{
		SpawnedRoom->Destroy();
		SpawnedRoom = nullptr;
	}
	
	if (SpawnedCamera)
	{
		SpawnedCamera->Destroy();
		SpawnedCamera = nullptr;
	}
}

void ACA_RoomSpawner::BeginPlay()
{
	Super::BeginPlay();
	
	if (CameraPreview)
	{
		CameraPreview->SetChildActorClass(nullptr);
		CameraPreview->DestroyChildActor();
	}
	
	if (RoomPreview)
	{
		RoomPreview->SetChildActorClass(nullptr);
		RoomPreview->DestroyChildActor();
	}
	
	SpawnRoom();
	SpawnCamera();
}





