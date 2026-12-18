// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GridObstacle.generated.h"

// TODO Nathan Strady : Add support with child actor component

UCLASS()
class GRIDSYSTEM_API AGridObstacle : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGridObstacle();
	
	virtual void OnConstruction(const FTransform& Transform) override;

	// Called every frame
	virtual void Tick(float DeltaTime) override;
protected:
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<USceneComponent> Scene;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnly)
	TObjectPtr<UStaticMeshComponent> MeshCollider;
	
	UPROPERTY(BlueprintReadWrite, EditDefaultsOnLY)
	TObjectPtr<UChildActorComponent> ChildActor_ObstacleMesh;
	
	UPROPERTY(BlueprintReadOnly, Transient)
	TObjectPtr<AActor> ObstacleVisual; 
	
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
	
private:
	void HandleVisualObstacleActorCreated(AActor* Actor);

};
