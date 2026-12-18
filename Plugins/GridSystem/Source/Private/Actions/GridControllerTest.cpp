// Fill out your copyright notice in the Description page of Project Settings.


#include "Actions/GridControllerTest.h"

#include "Actions/GridInteractionComponent.h"

AGridControllerTest::AGridControllerTest(const FObjectInitializer& InitializerModule) : Super(InitializerModule)
{
	GridInteractionComponent = CreateDefaultSubobject<UGridInteractionComponent>(TEXT("GridInteractionComponent"));
}

void AGridControllerTest::BeginPlay()
{
	Super::BeginPlay();
	checkf(GridInteractionComponent, TEXT("AGridControllerTest::BeginPlay() : GridInteractionComponent is not valid."));
	SetShowMouseCursor(true);
}

void AGridControllerTest::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	GridInteractionComponent->UpdateTileUnderCursor();
}
