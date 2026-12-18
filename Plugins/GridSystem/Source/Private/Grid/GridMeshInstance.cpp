// Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/GridMeshInstance.h"

#include "Components/InstancedStaticMeshComponent.h"
#include "DeveloperSettings/GridSettings.h"


AGridMeshInstance::AGridMeshInstance()
{
	PrimaryActorTick.bCanEverTick = false;

	InstancedStaticMeshComponent = CreateDefaultSubobject<UInstancedStaticMeshComponent>(TEXT("InstancedStaticMesh"));
	SetRootComponent(InstancedStaticMeshComponent);
	InstancedStaticMeshComponent->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	InstancedStaticMeshComponent->SetCollisionObjectType(ECC_WorldStatic);
	InstancedStaticMeshComponent->SetCollisionResponseToAllChannels(ECR_Ignore);
	InstancedStaticMeshComponent->SetNumCustomDataFloats(4);
	InstancedStaticMeshComponent->SetAbsolute(true, true, true);
	InstancedStaticMeshComponent->SetWorldTransform(FTransform::Identity);

	StateVisuals =
	{
		FTileStateVisual(ETileState::Selected, FLinearColor(1.0f, 0.8f, 0.0f)),
		FTileStateVisual(ETileState::Hovered, FLinearColor(0.0f, 0.6f, 1.0f)),
		FTileStateVisual(ETileState::IsNeighbour, FLinearColor(1.0f, 0.4f, 0.4f)),
		FTileStateVisual(ETileState::IsInPath, FLinearColor(1.0f, 0.7f, 0.85f)),
		FTileStateVisual(ETileState::IsInSpellRange, FLinearColor(1.f, 0.3f, 0.f)),
		FTileStateVisual(ETileState::IsInSpellRangeAoe, FLinearColor(1.f, 0.1f, 0.f)),
		FTileStateVisual(ETileState::EnemyTelegraph, FLinearColor(0.7f, 0.0f, 0.3f)),
		FTileStateVisual(ETileState::Reachable, FLinearColor(0.0f, 0.6f, 0.7f))
	};
}

void AGridMeshInstance::GetColorFromStates(const TArray<ETileState>& TileStates, FLinearColor& OutColor)
{
	for (const FTileStateVisual& Visual : StateVisuals)
	{
		if (TileStates.Contains(Visual.State))
		{
			OutColor = Visual.Color;
			return;
		}
	}
	
	OutColor = DefaultColor;
	return;
}

void AGridMeshInstance::InitializeGridMeshInstance(UStaticMesh* Mesh, UMaterialInterface* Material, const FLinearColor& Color, const ECollisionEnabled::Type CollisionType) const
{
	checkf(InstancedStaticMeshComponent, TEXT("AGridMeshInstance::InitializeGridMeshInstance() : Instanced Static Mesh Component is invalid."));
	InstancedStaticMeshComponent->SetCollisionResponseToChannel(GetDefault<UGridSettings>()->GridTraceChannel, ECR_Block);
	InstancedStaticMeshComponent->SetStaticMesh(Mesh);
	InstancedStaticMeshComponent->SetMaterial(0, Material);
	InstancedStaticMeshComponent->SetVectorParameterValueOnMaterials(TEXT("Color"), FVector(Color.R, Color.G, Color.B));
	InstancedStaticMeshComponent->SetCollisionEnabled(CollisionType);
	
	
}

void AGridMeshInstance::AddInstance(const FIntPoint& Index, const FTransform& Transform,
	const TArray<ETileState>& TileStates)
{
	checkf(InstancedStaticMeshComponent, TEXT("AGridMeshInstance::AddInstance() : Instanced Static Mesh Component is invalid."));
	
	RemoveInstance(Index);
	const int32 i = InstancedStaticMeshComponent->AddInstance(Transform, true);
	const int32 ArrayIndex = InstanceIndexes.Add(Index);

	ensureMsgf(
		i == ArrayIndex,
		TEXT("AGridMeshInstance::AddInstance() : Instance index desynchronized! ISM: %d / Array: %d"),
		i,
		ArrayIndex
	);
	
	FLinearColor TileColor;
	GetColorFromStates(TileStates, TileColor);
	InstancedStaticMeshComponent->SetCustomDataValue(i, 0, TileColor.R, false);
	InstancedStaticMeshComponent->SetCustomDataValue(i, 1, TileColor.G, false);
	InstancedStaticMeshComponent->SetCustomDataValue(i, 2, TileColor.B, false);
	InstancedStaticMeshComponent->SetCustomDataValue(i, 3, 1.f, true);
}

void AGridMeshInstance::RebuildInstances(const TArray<FIntPoint>& Indexes, const TArray<FTransform>& Transforms)
{
	checkf(InstancedStaticMeshComponent, TEXT("AGridMeshInstance::RebuildInstances() : Instanced Static Mesh Component is invalid."));
	checkf(Indexes.Num() == Transforms.Num(), TEXT("AGridMeshInstance::RebuildInstances() : Indexes and Transforms size mismatch."));

	ClearInstances();
	if (Transforms.IsEmpty())
	{
		return;
	}

	InstancedStaticMeshComponent->PreAllocateInstancesMemory(Transforms.Num());
	InstancedStaticMeshComponent->AddInstances(Transforms, false, true,false);
	InstanceIndexes = Indexes;   

	FLinearColor TileColor;
	GetColorFromStates({}, TileColor);  

	for (int32 i = 0; i < Transforms.Num(); ++i)
	{
		InstancedStaticMeshComponent->SetCustomDataValue(i, 0, TileColor.R, false);
		InstancedStaticMeshComponent->SetCustomDataValue(i, 1, TileColor.G, false);
		InstancedStaticMeshComponent->SetCustomDataValue(i, 2, TileColor.B, false);
		InstancedStaticMeshComponent->SetCustomDataValue(i, 3, 1.f, false);
	}
	InstancedStaticMeshComponent->MarkRenderStateDirty();
}

void AGridMeshInstance::RemoveInstance(const FIntPoint& Index)
{
	checkf(InstancedStaticMeshComponent, TEXT("AGridMeshInstance::RemoveInstance() : Instanced Static Mesh Component is invalid."));
	const int32 FoundInstance = InstanceIndexes.Find(Index);
	if (FoundInstance == INDEX_NONE)
	{
		return; 
	}
	const bool bRemoved = InstancedStaticMeshComponent->RemoveInstance(FoundInstance);
	if (!ensureMsgf(bRemoved, TEXT("Failed to remove instance.")))
	{
		return;
	}
	InstanceIndexes.RemoveAt(FoundInstance);
}

void AGridMeshInstance::ClearInstances()
{
	checkf(InstancedStaticMeshComponent, TEXT("AGridMeshInstance::ClearInstances() : Instanced Static Mesh Component is invalid."));
	InstancedStaticMeshComponent->ClearInstances();
	InstanceIndexes.Reset();
}




