// Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/GridObstacle.h"

#include "DeveloperSettings/GridSettings.h"


// Sets default values
AGridObstacle::AGridObstacle()
{
	PrimaryActorTick.bCanEverTick = true;
	
	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);
	
	MeshCollider = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Collider"));
	MeshCollider->SetupAttachment(Scene);
	MeshCollider->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	MeshCollider->SetCollisionObjectType(ECC_WorldStatic);
	MeshCollider->SetCollisionResponseToAllChannels(ECR_Ignore);
	MeshCollider->SetCollisionResponseToChannel(GetDefault<UGridSettings>()->GroundTraceChannel, ECR_Overlap);
	
	ChildActor_ObstacleMesh = CreateDefaultSubobject<UChildActorComponent>("Mesh");
	ChildActor_ObstacleMesh->SetupAttachment(MeshCollider);
	ChildActor_ObstacleMesh->OnChildActorCreated().AddUObject(this, &AGridObstacle::HandleVisualObstacleActorCreated);
}

void AGridObstacle::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	if (!ensureMsgf(MeshCollider, TEXT("AGridObstacle::OnConstruction() : MeshCollider is invalid.")))
	{
		return;
	}
	SetActorHiddenInGame(true);
	MeshCollider->SetScalarParameterValueOnMaterials("IsFilled", 1.f);
}

// Called when the game starts or when spawned
void AGridObstacle::BeginPlay()
{
	Super::BeginPlay();
	
}

void AGridObstacle::HandleVisualObstacleActorCreated(AActor* Actor)
{
	ensureMsgf(false, TEXT("AGridObstacle::HandleVisualObstacleActorCreated() : Not implemented"));
}

// Called every frame
void AGridObstacle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

