// Fill out your copyright notice in the Description page of Project Settings.


#include "Grid/GridInstance.h"

#include "GridLog.h"
#include "DeveloperSettings/GridSettings.h"
#include "Grid/GridObstacle.h"
#include "Grid/GridShapeDefinition.h"
#include "Grid/GridVisual.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetSystemLibrary.h"
#include "DrawDebugHelpers.h"
#include "Engine/LocalPlayer.h"
#include "Engine/World.h"
#include "Engine/GameViewportClient.h"
#include "UnrealClient.h"
#include "Grid/GridPathfinding.h"
#include "Utils/GridUtilities.h"


AGridInstance::AGridInstance()
{
	PrimaryActorTick.bCanEverTick = true;
	USceneComponent* GridRoot = CreateDefaultSubobject<USceneComponent>(TEXT("GridRoot"));
	SetRootComponent(GridRoot);
	
	ChildActor_GridVisual = CreateDefaultSubobject<UChildActorComponent>(TEXT("ChildActor_GridVisual"));

	ChildActor_GridVisual->SetChildActorClass(AGridVisual::StaticClass());
	ChildActor_GridVisual->SetupAttachment(GridRoot);
	ChildActor_GridVisual->OnChildActorCreated().AddUObject(this, &AGridInstance::InternalGridVisualCreated);
	
	ChildActor_GridPathfinding = CreateDefaultSubobject<UChildActorComponent>(TEXT("ChildActor_GridPathfinding"));
	ChildActor_GridPathfinding->SetChildActorClass(AGridPathfinding::StaticClass());
	ChildActor_GridPathfinding->SetupAttachment(GridRoot);
	ChildActor_GridPathfinding->OnChildActorCreated().AddUObject(this, &AGridInstance::InternalGridPathfindingCreated);
}

void AGridInstance::DestroyGrid()
{
	if (!IsValid(GridVisual))
	{
		return;
	}
	
	TileMap.Reset();
	if (IsValid(GridPathfinding))
	{
		GridPathfinding->ClearGeneratedData();  
	}
	GridVisual->DestroyGridVisual();
	OnGridDestroyed.Broadcast();
}

void AGridInstance::AddTile(const FTileData& Data)
{
	checkf(IsValid(GridVisual), TEXT("AGridInstance::AddTile() : Grid Visual is not valid."));
	TileMap.Add(Data.Index, Data);
	GridVisual->UpdateTileVisual(Data);
	OnTileDataUpdated.Broadcast(Data.Index);
}

void AGridInstance::RemoveTile(const FTileData& Data)
{
	checkf(IsValid(GridVisual), TEXT("AGridInstance::RemoveTile() : Grid Visual is not valid."));
	if (!TileMap.Remove(Data.Index))
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::RemoveTile() : Unable to remove the tile data in the tilemap."))
		return;
	}
	
	GridVisual->UpdateTileVisual(Data);
	OnTileDataUpdated.Broadcast(Data.Index);
}

void AGridInstance::AddStateToTile(const FIntPoint& Index, const ETileState State)
{
	FTileData* TileData = TileMap.Find(Index);
	if (!TileData)
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::AddStateToTile() : Unable to find the tile data in the tilemap."));
		return;
	}
	
	if (TileData->TileStates.Contains(State))
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("State already applied."));
		return;
	}

	TileData->TileStates.Add(State);
	TileMap.Add(Index, *TileData);
	GridVisual->UpdateTileVisual(*TileData);
}

void AGridInstance::RemoveStateFromTile(const FIntPoint& Index, const ETileState State)
{
	FTileData* TileData = TileMap.Find(Index);
	if (!TileData)
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::RemoveStateFromTile() : Unable to find tile (%d, %d) in the tilemap."), Index.X, Index.Y);
		return;
	}
	
	if (TileData->TileStates.Remove(State) == 0)
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::RemoveStateFromTile() : Tile (%d, %d) does not have the requested state."), Index.X, Index.Y);
		return;
	}
	
	GridVisual->UpdateTileVisual(*TileData);
}

void AGridInstance::AddStateToTiles(const TArray<FIntPoint>& Indexes, const ETileState State)
{
	for (const FIntPoint& Index : Indexes)
	{
		AddStateToTile(Index, State);
	}
}

void AGridInstance::RemoveStateFromTiles(const TArray<FIntPoint>& Indexes, const ETileState State)
{
	for (const FIntPoint& Index : Indexes)
	{
		RemoveStateFromTile(Index, State);
	}
}

bool AGridInstance::GetCursorLocationOnGrid(const int32 PlayerIndex, FVector& OutLocation) const
{
	const APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), PlayerIndex);
	const UGridSettings* Settings = GetDefault<UGridSettings>();
	if (!ensureMsgf(IsValid(PC), TEXT("AGridInstance::GetCursorLocationOnGrid() : Player Controller is invalid.")))
	{
		return false;
	}
	
	FHitResult CursorHit;
	if (PC->GetHitResultUnderCursorByChannel(
			UEngineTypes::ConvertToTraceType(Settings->GridTraceChannel), false, CursorHit))
	{
		OutLocation = CursorHit.Location;
		return true;
	}
	
	FVector Origin, Direction;
	if (!PC->DeprojectMousePositionToWorld(Origin, Direction))
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::GetCursorLocationOnGrid() : Deproject failed"));
		return false;
	}
	
	const float Denom = Direction.Z;
	if (FMath::IsNearlyZero(Denom))
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::GetCursorLocationOnGrid() : Ray parallel to plane, Dir=%s"), *Direction.ToString());
		return false;
	}

	const float T = (GridCenterLocation.Z - Origin.Z) / Denom;
	if (T < 0.f)
	{

		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::GetCursorLocationOnGrid() : Plane behind camera. GridZ=%f OriginZ=%f DirZ=%f"),
			GridCenterLocation.Z, Origin.Z, Direction.Z);
		return false;
	}

	OutLocation = Origin + Direction * T;
	return true;
}

FIntPoint AGridInstance::GetTileIndexFromWorldPosition(const FVector& Location) const
{
	const FVector LocationOnGrid = GridRotation.UnrotateVector(Location - GridBottomLeftCorner);

	FVector SnappedLocationOnGrid;
	UGridUtilities::SnapVectorToVector(LocationOnGrid, GridTileSize, SnappedLocationOnGrid);

	return FIntPoint(
		FMath::RoundToInt(SnappedLocationOnGrid.X / GridTileSize.X),
		FMath::RoundToInt(SnappedLocationOnGrid.Y / GridTileSize.Y));
}

bool AGridInstance::GetTileWorldLocationFromIndexPosition(const FIntPoint& Index, FVector& OutLocation) const
{
	const FTileData* TileData = TileMap.Find(Index);
	if (!TileData)
	{
		return false;
	}

	OutLocation = TileData->GetTileTransform().GetLocation();
	return true;
}

FIntPoint AGridInstance::GetTileIndexUnderCursor(const int32 PlayerIndex) const
{
	FVector Location;
	if (!GetCursorLocationOnGrid(PlayerIndex, Location))
	{
		return FIntPoint(0, 0);
	}
	
	return GetTileIndexFromWorldPosition(Location);
}


TArray<FIntPoint> AGridInstance::GetAllTilesWithState(const ETileState State) const
{
	TArray<FIntPoint> Result;
	for (const TPair<FIntPoint, FTileData>& Pair : TileMap)
	{
		if (Pair.Value.TileStates.Contains(State))
		{
			Result.Add(Pair.Key);
		}
	}
	return Result;
}

void AGridInstance::ClearStateFromTiles(const ETileState State)
{
	const TArray<FIntPoint> Tiles = GetAllTilesWithState(State);
	for (const FIntPoint& Tile : Tiles)
	{
		RemoveStateFromTile(Tile, State);
	}
}

void AGridInstance::SetOffsetFromGround(const float Offset)
{
	OffsetFromGround = Offset;
	if (IsValid(GridVisual))
	{
		GridVisual->SetGridOffsetFromGround(OffsetFromGround);
	}
}

void AGridInstance::SetActorOnTile(const FIntPoint& Index, AActor* Actor)
{
	FTileData* TileData = TileMap.Find(Index);
	if (!TileData)
	{
		UE_LOG(LogGridSystem, Verbose, TEXT("AGridInstance::SetActorOnTile() : Unable to find tile (%d, %d) in the tilemap."), Index.X, Index.Y);
		return;
	}

	TileData->SetActorOnTile(Actor);
	OnTileDataUpdated.Broadcast(Index);
}

bool AGridInstance::IsTileWalkable(const FIntPoint& Index) const
{
	const FTileData* const TileData = TileMap.Find(Index);
	if (!TileData)
	{
		return false;
	}
	
	return TileData->IsTileTypeWalkable();
}

bool AGridInstance::IsTileFree(const FIntPoint& Index) const
{
	const FTileData* const TileData = TileMap.Find(Index);
	if (!TileData)
	{
		return false;
	}
	
	return TileData->IsFree();
}

bool AGridInstance::IsIndexInGrid(const FIntPoint& Index) const
{
	return Index.X >= 0 && Index.X < GridTileCount.X 
		&& Index.Y >= 0 && Index.Y < GridTileCount.Y;
}

// Called when the game starts or when spawned
void AGridInstance::BeginPlay()
{
	Super::BeginPlay();
}

void AGridInstance::CalculateCenterAndGridBottomLeftCorner(FVector& Center, FVector& BottomLeft) const
{
	const FVector LocalCenter = GridRotation.UnrotateVector(GridCenterLocation);

	// Odd count -> center on a tile center, even count -> center on a vertex
	const double OffsetX = UGridUtilities::IsIntEven(GridTileCount.X) ? 0.0 : GridTileSize.X * 0.5;
	const double OffsetY = UGridUtilities::IsIntEven(GridTileCount.Y) ? 0.0 : GridTileSize.Y * 0.5;

	const FVector SnappedLocalCenter(
		FMath::GridSnap(LocalCenter.X - OffsetX, GridTileSize.X) + OffsetX,
		FMath::GridSnap(LocalCenter.Y - OffsetY, GridTileSize.Y) + OffsetY,
		LocalCenter.Z);

	Center = GridRotation.RotateVector(SnappedLocalCenter);

	// Index (0,0) tile center, computed in grid space then rotated into world space
	const FVector LocalHalfExtent(
		(GridTileCount.X - 1) * 0.5 * GridTileSize.X,
		(GridTileCount.Y - 1) * 0.5 * GridTileSize.Y,
		0.0);

	BottomLeft = Center - GridRotation.RotateVector(LocalHalfExtent);
}

ETileType AGridInstance::TraceForGround(const FVector& Location, FVector& OutLocation) const
{	
	const UGridSettings* Settings = GetDefault<UGridSettings>();
	
	const float Radius = GridTileSize.X * 0.33f;
	const FVector Start = Location + FVector(0.0, 0.0, Settings->TraceHalfHeight);
	const FVector End = Location - FVector(0.0, 0.0, Settings->TraceHalfHeight);
	
	TArray<FHitResult> Hits;
	UKismetSystemLibrary::SphereTraceMulti(
		GetWorld(),
		Start, End, Radius,
		UEngineTypes::ConvertToTraceType(Settings->GroundTraceChannel),
		false,
		TArray<AActor*>(),
		EDrawDebugTrace::ForDuration,
		Hits,
		true,
		FLinearColor::Red ,
		FLinearColor::Green,
		0.2f);
	
	if (Hits.Num() <= 0)
	{
		OutLocation = Location;
		return None;
	}
	
	bool bIsObstacle = false;
	const FHitResult* GroundHit = nullptr;

	for (const FHitResult& Hit : Hits)
	{
		if (Cast<AGridObstacle>(Hit.GetActor()))
		{
			bIsObstacle = true;
		}
		else if (!GroundHit && Hit.bBlockingHit && !Hit.bStartPenetrating)
		{
			GroundHit = &Hit;
		}
	}

	if (!GroundHit)
	{
		OutLocation = Location;
		return None;
	}

	const float RefZ = GetActorLocation().Z;
	const float RetZ = RefZ + FMath::GridSnap(GroundHit->Location.Z - Radius - RefZ, GridTileSize.Z);
	OutLocation = FVector(Location.X, Location.Y, RetZ);
	return bIsObstacle ? Obstacle : Normal;
}

void AGridInstance::InternalGridVisualCreated(AActor* ChildActor)
{
	GridVisual = Cast<AGridVisual>(ChildActor);
	ensureMsgf(IsValid(GridVisual), TEXT("AGridInstance::HandleGridVisualCreated() : Failed to cast ChildActor (%s) to AGridVisual."), *GetNameSafe(ChildActor));
}

void AGridInstance::InternalGridPathfindingCreated(AActor* ChildActor)
{
	GridPathfinding = Cast<AGridPathfinding>(ChildActor);
	if (!ensureMsgf(IsValid(GridPathfinding), TEXT("AGridInstance::HandleGridPathfindingCreated() : Failed to cast ChildActor (%s) to AGridPathfinding."), *GetNameSafe(ChildActor)))
	{
		return;
	}
	GridPathfinding->Grid = this;
}


// Called every frame
void AGridInstance::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGridInstance::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
}

bool AGridInstance::SpawnGrid(const FVector& CenterLocation, const FVector& TileSize, const FIntPoint& TileCount,
                              const UGridShapeDefinition* Shape, const bool bUseEnvironment)
{
	UE_LOG(LogGridSystem, Log, TEXT("SpawnGrid [%s] on %s : Loc=%s Yaw=%.2f TileSize=%s Count=%s"),
		GetWorld()->IsGameWorld() ? TEXT("Runtime") : TEXT("Editor"), *GetNameSafe(this),
		*GetActorLocation().ToString(), GetActorRotation().Yaw, *TileSize.ToString(), *TileCount.ToString());
	
	if (!IsValid(GridVisual))
	{
		GridVisual = Cast<AGridVisual>(ChildActor_GridVisual->GetChildActor());
	}

	if (!ensureMsgf(IsValid(GridVisual), TEXT("AGridInstance::SpawnGrid() : Grid Visual is invalid.")) ||
		!ensureMsgf(Shape, TEXT("AGridInstance::SpawnGrid() : Shape is invalid.")))
	{
		return false;
	}

	GridCenterLocation = CenterLocation;
	GridTileSize = TileSize;
	GridTileCount = TileCount;
	ShapeDefinition = Shape;
	bShouldUseEnvironmentToGenerateTheGrid = bUseEnvironment;

	// Yaw only: the grid must stay horizontal (cursor plane projection, vertical ground traces)
	GridRotation = FRotator(0.0, GetActorRotation().Yaw, 0.0).Quaternion();

	DestroyGrid();
	if (!ensureMsgf(GridVisual->InitializeGridVisual(this), TEXT("AGridInstance::SpawnGrid(): Grid Visual failed to initialize.")))
	{
		return false;
	}

	CalculateCenterAndGridBottomLeftCorner(GridCenterLocation, GridBottomLeftCorner);

	TileMap.Reserve(GridTileCount.X * GridTileCount.Y);

	for (int32 i = 0; i < GridTileCount.X; i++)
	{
		for (int32 j = 0; j < GridTileCount.Y; j++)
		{
			ETileType TileType = Normal;

			// Offset in grid space, rotated into world space
			const FVector LocalOffset(GridTileSize.X * i, GridTileSize.Y * j, 1.0);
			FVector TileLocation = GridBottomLeftCorner + GridRotation.RotateVector(LocalOffset);

			if (bUseEnvironment)
			{
				FVector NewLocation;
				TileType = TraceForGround(TileLocation, NewLocation);
				TileLocation = NewLocation;
			}

			const FTransform TileTransform(
				GridRotation,
				TileLocation,
				GridTileSize / ShapeDefinition->MeshSize);

			const FIntPoint Index(i, j);
			TileMap.Add(Index, FTileData(Index, TileType, TileTransform));
		}
	}

	GridVisual->BuildAllTiles(TileMap);
	OnGridGenerated.Broadcast();
	return true;
}

bool AGridInstance::RebuildGrid()
{
	if (!ShapeDefinition) return false;
	return SpawnGrid(GetActorLocation(), GridTileSize, GridTileCount, ShapeDefinition, bShouldUseEnvironmentToGenerateTheGrid);
}

#if WITH_EDITOR
void AGridInstance::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	// Skip while a slider is being dragged, only regenerate when the value is committed.
	if (PropertyChangedEvent.ChangeType == EPropertyChangeType::Interactive)
	{
		return;
	}

	PreviewGridInEditor();
}

void AGridInstance::PostEditMove(const bool bFinished)
{
	Super::PostEditMove(bFinished);
	if (bFinished)
	{
		PreviewGridInEditor();
	}
}

void AGridInstance::PreviewGridInEditor()
{
	const UWorld* World = GetWorld();
	if (!bPreviewInEditor || !World || World->IsGameWorld())
	{
		return;
	}
	
	if (!ShapeDefinition)
	{
		UE_LOG(LogGridSystem, Warning, TEXT("AGridInstance::PreviewGridInEditor() : No ShapeDefinition on %s, set it on the child actor template."), *GetNameSafe(this));
		return;
	}
	
	RebuildGrid();
}
#endif
