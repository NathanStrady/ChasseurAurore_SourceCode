// Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/GridVisual.h"

#include "GridLog.h"
#include "DeveloperSettings/GridSettings.h"
#include "Grid/GridInstance.h"
#include "Grid/GridMeshInstance.h"
#include "UI/Others/DebugTextOnTiles.h"


// Sets default values
AGridVisual::AGridVisual()
{
	PrimaryActorTick.bCanEverTick = false;
	
	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);
	Scene->SetAbsolute(true, true, true);
	SetActorLocation(FVector::ZeroVector);
	SetActorRotation(FRotator::ZeroRotator);
	SetActorScale3D(FVector::OneVector);
	
	ChildActor_GridMeshInstance = CreateDefaultSubobject<UChildActorComponent>(TEXT("ChildActor_GridMeshInstance"));
	ChildActor_GridMeshInstance->SetupAttachment(Scene);
	
	ChildActor_DebugTileText = CreateDefaultSubobject<UChildActorComponent>(TEXT("ChildActor_DebugTileText"));
	ChildActor_DebugTileText->SetupAttachment(RootComponent);
}

bool AGridVisual::InitializeGridVisual(AGridInstance* GridInstance)
{
	if (!ensureMsgf(IsValid(GridInstance), TEXT("AGridVisual::InitializeGridVisual() : GridInstance is invalid.")))
	{
		return false;
	}

	if (!ensureMsgf(IsValid(ChildActor_GridMeshInstance), TEXT("AGridVisual::InitializeGridVisual() : ChildActor_GridMeshInstance is invalid.")))
	{
		return false;
	}

	// Always resolve from the component, the cached pointer can be stale after a child actor recreation.
	AGridMeshInstance* NewGridMesh = Cast<AGridMeshInstance>(ChildActor_GridMeshInstance->GetChildActor());
	if (!ensureMsgf(IsValid(NewGridMesh), TEXT("AGridVisual::InitializeGridVisual() : Child actor is not a valid AGridMeshInstance.")))
	{
		GridMesh = nullptr;
		return false;
	}

	const UGridShapeDefinition* GridShapeDefinition = GridInstance->GetShapeDefinition();
	if (!ensureMsgf(IsValid(GridShapeDefinition), TEXT("AGridVisual::InitializeGridVisual() : Grid Shape Definition is invalid.")))
	{
		return false;
	}

	if (!ensureMsgf(GridShapeDefinition->FlatMesh, TEXT("AGridVisual::InitializeGridVisual() : FlatMesh is not set in the shape definition.")))
	{
		return false;
	}

	// Everything is valid, only now we commit the state.
	Grid = GridInstance;
	GridMesh = NewGridMesh;
	GridMesh->InitializeGridMeshInstance(GridShapeDefinition->FlatMesh, GridShapeDefinition->FlatMaterial);

	// The grid is in world space, the visual must not inherit anything from the instance.
	SetActorTransform(FTransform::Identity);

	// Offset the grid for avoiding flickering.
	SetGridOffsetFromGround(Grid->GetOffsetFromGround());
	return true;
}

void AGridVisual::UpdateTileVisual(const FTileData& Data) const
{
	if (!ensureMsgf(IsValid(GridMesh), TEXT("AGridVisual::UpdateTileVisual() : GridMesh is invalid.")))
	{
		return;
	}
	
	GridMesh->RemoveInstance(Data.Index);
	if (Data.IsTileTypeWalkable())
	{
		GridMesh->AddInstance(Data.Index, Data.Transform, Data.TileStates);
	}
}

void AGridVisual::DestroyGridVisual() const
{
	if (!IsValid(GridMesh))
	{
		return;
	}
	
	GridMesh->ClearInstances();
}

void AGridVisual::SetGridOffsetFromGround(const float Offset)
{
	FVector CurrentLocation = GetActorLocation();
	CurrentLocation.Z =	Offset;
	SetActorLocation(CurrentLocation);
}

void AGridVisual::PostInitProperties()
{
	Super::PostInitProperties();
#if WITH_EDITOR
	if (!HasAnyFlags(RF_ClassDefaultObject))
	{
		SettingsChangedHandle = GetMutableDefault<UGridSettings>()->OnSettingChanged().AddUObject(this, &AGridVisual::OnGridSettingsChanged);
	}
#endif
}

void AGridVisual::BeginDestroy()
{
#if WITH_EDITOR
	if (SettingsChangedHandle.IsValid())
	{
		if (UGridSettings* Settings = GetMutableDefault<UGridSettings>())
		{
			Settings->OnSettingChanged().Remove(SettingsChangedHandle);
		}
		SettingsChangedHandle.Reset();
	}
#endif
	Super::BeginDestroy();
}

void AGridVisual::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyClassesFromSettings();
}

void AGridVisual::ApplyClassesFromSettings() const
{
	const UGridSettings* Settings = GetDefault<UGridSettings>();

	const auto ApplyClass = [](UChildActorComponent* Component, const TSubclassOf<AActor>& NewClass)
	{
		if (!Component || Component->GetChildActorClass() == NewClass)
		{
			return;
		}

		Component->SetChildActorClass(NewClass);
		if (Component->IsRegistered())
		{
			Component->CreateChildActor();
		}
	};

	TSubclassOf<AActor> MeshClass = Settings->GridMeshInstanceClass.LoadSynchronous();
	if (!MeshClass)
	{
		UE_LOG(LogGridSystem, Warning, TEXT("AGridVisual::ApplyClassesFromSettings() : Grid Mesh Instance Class is not set in the Grid project settings, falling back to AGridMeshInstance."));
		MeshClass = AGridMeshInstance::StaticClass();
	}

	TSubclassOf<AActor> DebugTextClass = Settings->GridDebugText;
	if (!DebugTextClass)
	{
		UE_LOG(LogGridSystem, Warning, TEXT("AGridVisual::ApplyClassesFromSettings() : Grid Debug Text class is not set in the Grid project settings, falling back to ADebugTextOnTiles."));
		DebugTextClass = ADebugTextOnTiles::StaticClass();
	}

	ApplyClass(ChildActor_GridMeshInstance, MeshClass);
	ApplyClass(ChildActor_DebugTileText, DebugTextClass);
}

void AGridVisual::BuildAllTiles(const TMap<FIntPoint, FTileData>& Tiles) const
{
	TArray<FIntPoint> Indexes;
	TArray<FTransform> Transforms;
	Indexes.Reserve(Tiles.Num());
	Transforms.Reserve(Tiles.Num());
	
	for (const TPair<FIntPoint, FTileData>& Data : Tiles)
	{
		if (!Data.Value.IsTileTypeWalkable())
		{
			continue;
		}
		Indexes.Add(Data.Key);
		Transforms.Add(Data.Value.Transform);
	}

	GridMesh->RebuildInstances(Indexes, Transforms);
}

#if WITH_EDITOR
void AGridVisual::OnGridSettingsChanged(UObject* Settings, FPropertyChangedEvent& PropertyChangedEvent)
{
	const FName PropertyName = PropertyChangedEvent.GetPropertyName();
	if (PropertyName != GET_MEMBER_NAME_CHECKED(UGridSettings, GridMeshInstanceClass) &&
		PropertyName != GET_MEMBER_NAME_CHECKED(UGridSettings, GridDebugText))
	{
		return;
	}

	ApplyClassesFromSettings();
	
	if (IsValid(Grid))
	{
		InitializeGridVisual(Grid);
	}
}
#endif



