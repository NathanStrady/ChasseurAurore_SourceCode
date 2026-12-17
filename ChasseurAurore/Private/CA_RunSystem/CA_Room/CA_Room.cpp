// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_RunSystem/CA_Room/CA_Room.h"


// Sets default values
ACA_Room::ACA_Room()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Root = CreateDefaultSubobject<USceneComponent>("Root");
	SetRootComponent(Root);
	
	Visuals = CreateDefaultSubobject<USceneComponent>(TEXT("Visuals"));
	Visuals->SetupAttachment(Root);
	
	CameraPivot = CreateDefaultSubobject<USceneComponent>(TEXT("CameraPivot"));
	CameraPivot->SetupAttachment(Root);
}

// Called when the game starts or when spawned
void ACA_Room::BeginPlay()
{
	Super::BeginPlay();
	
}

void ACA_Room::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void ACA_Room::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}


