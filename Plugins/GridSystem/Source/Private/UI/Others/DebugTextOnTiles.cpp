// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/Others/DebugTextOnTiles.h"
#include "Components/TextRenderComponent.h"
#include "Engine/TextRenderActor.h"
#include "Grid/GridInstance.h"
#include "Grid/GridPathfinding.h"
#include "TimerManager.h"


// Sets default values
ADebugTextOnTiles::ADebugTextOnTiles()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
}

ATextRenderActor* ADebugTextOnTiles::GetTextActor(const FIntPoint& Index)
{
	ATextRenderActor* Actor = SpawnedTexts.FindRef(Index);
	if (IsValid(Actor))
	{
		return Actor;
	}

	UWorld* World = GetWorld();
	if (!ensure(World))
	{
		return nullptr;
	}

	FActorSpawnParameters SpawnInfo;
	SpawnInfo.Owner = this;
	Actor = World->SpawnActor<ATextRenderActor>(ATextRenderActor::StaticClass(), FTransform::Identity, SpawnInfo);
	if (!ensureMsgf(Actor, TEXT("ADebugTextOnTiles::GetTextActor(): Failed to spawn TextRenderActor.")))
	{
		return nullptr;
	}

	SpawnedTexts.Add(Index, Actor);
	Actor->SetActorTickEnabled(false);
	Actor->SetActorEnableCollision(false);

	UTextRenderComponent* TextRender = Actor->GetTextRender();
	TextRender->SetHorizontalAlignment(EHTA_Center);
	TextRender->SetVerticalAlignment(EVRTA_TextCenter);

	return Actor;
}

bool ADebugTextOnTiles::WantToDisplayAnyText() const
{
	return bShowTileIndexes || bShowCostToEnterTile || bShowCostFromStart || bShowMinimalCostToTarget || bShowSortOrder;
}

void ADebugTextOnTiles::UpdateTextOnTile(const FIntPoint& Index)
{
	checkf(Grid, TEXT("ADebugTextOnTiles::UpdateTextOnTile(): Grid is invalid."))
	if (!WantToDisplayAnyText())
	{
		return;
	}
	
	
	const FTileData* const Data = Grid->GetGridTileMap().Find(Index);
	if (!Data || !Data->IsTileTypeWalkable())
	{
		DestroyTextActor(Index);
		return;
	}
	
	ATextRenderActor* TextActor = GetTextActor(Index);
	if (!ensureMsgf(IsValid(TextActor), TEXT("ADebugTextOnTiles::UpdateTextOnTile(): TextActor is Invalid.")))
	{
		return;
	}
	
	TArray<FString> Text;
	TArray<int32> TextLength;
	FString CurrentText;
	if (bShowTileIndexes)
	{
		CurrentText = FString::Printf(TEXT("%d, %d"), Index.X, Index.Y);
		Text.Add(CurrentText);
		TextLength.Add(CurrentText.Len());
	}
	
	if (bShowCostFromStart || bShowCostToEnterTile || bShowMinimalCostToTarget || bShowSortOrder)
	{
		const AGridPathfinding* const Pathfinding = Grid->GetGridPathfinding();
		const FTilePathData* const PathfindingData = Pathfinding->GetPathfindingMap().Find(Index);
		if (PathfindingData)
		{
			if (bShowCostToEnterTile)
			{
				CurrentText = FString::Printf(TEXT("Enter: %d"), PathfindingData->GetCostToEnterTile());
				Text.Add(CurrentText);
				TextLength.Add(CurrentText.Len());
			}
			
			if (bShowCostFromStart)
			{
				// Nathan Strady : Better way to write this
				if (PathfindingData->GetCostFromStart() != 999999)
				{
					CurrentText = FString::Printf(TEXT("G: %d"), PathfindingData->GetCostFromStart());
					Text.Add(CurrentText);
					TextLength.Add(CurrentText.Len());
				}
			}
			
			if (bShowMinimalCostToTarget)
			{
				// Nathan Strady : Better way to write this
				if (PathfindingData->GetMinimumCostToTarget() != 999999)
				{
					CurrentText = FString::Printf(TEXT("H: %d"), PathfindingData->GetMinimumCostToTarget());
					Text.Add(CurrentText);
					TextLength.Add(CurrentText.Len());
				}
			}
			
			if (bShowSortOrder)
			{
				const TArray<FTilePathData>& CurrentOpenList = Pathfinding->GetOpenList();
				const FTilePathData* FoundData = CurrentOpenList.FindByPredicate([Index](const FTilePathData& Data)
				{
				   return Data.GetIndex() == Index;
				});

				if (FoundData)
				{
					const FTilePathDataPredicate Predicate;
					int32 SortOrder = 1;

					for (const FTilePathData& Other : CurrentOpenList)
					{
						if (Predicate(Other, *FoundData))
						{
							SortOrder++;
						}
					}

					CurrentText = FString::Printf(TEXT("Order: %d"), SortOrder);
				}
				else
				{
					CurrentText = TEXT("Order: -");
				}

				Text.Add(CurrentText);
				TextLength.Add(CurrentText.Len());
			}
		}
	}
	
	if (Text.IsEmpty())
	{
		DestroyTextActor(Index);
		return;
	}
	
	UTextRenderComponent* TextRender = TextActor->GetTextRender();
	TextRender->SetText(FText::FromString(FString::Join(Text, TEXT("\n"))));

	const float TileSize = FMath::Min(Grid->GetGridTileSize().X, Grid->GetGridTileSize().Y) * 0.9f; 

	float Scale = 1.f;
	const FVector TextSize = TextRender->GetTextLocalSize(); 
	if (TextSize.Y > KINDA_SMALL_NUMBER && TextSize.Z > KINDA_SMALL_NUMBER)
	{
		Scale = FMath::Min(TileSize / TextSize.Y, TileSize / TextSize.Z);
	}

	TextActor->SetActorTransform(FTransform(
		FRotator(90.f, 180.f, 0.f),
		Data->GetTileTransform().GetLocation() + FVector(0.f, 0.f, 20.f),
		FVector(Scale)));
}

void ADebugTextOnTiles::UpdateTextOnAllTiles() 
{
	if (!WantToDisplayAnyText())
	{
		ClearAllTextActors();
		return;
	}
	
	TArray<FIntPoint> Indexes;
	Grid->GetGridTileMap().GenerateKeyArray(Indexes);
	for (auto& Index : Indexes)
	{
		UpdateTextOnTile(Index);
	}
}

bool ADebugTextOnTiles::DestroyTextActor(const FIntPoint& Index)
{
	UWorld* World = GetWorld();
	if (!ensure(World))
	{
		return false;
	}
	
	ATextRenderActor* const Actor = SpawnedTexts.FindRef(Index);
	if (!IsValid(Actor))
	{
		return false;
	}
	
	World->DestroyActor(Actor);
	SpawnedTexts.Remove(Index);
	return true;
}

void ADebugTextOnTiles::ClearAllTextActors()
{
	UWorld* World = GetWorld();
	if (!ensure(World))
	{
		return;
	}
	
	for (auto& TextActor : SpawnedTexts)
	{
		AActor* const Actor = TextActor.Value;
		if (IsValid(Actor) && !World->DestroyActor(Actor))
		{
			return;
		}
	}
	
	SpawnedTexts.Reset();
}

void ADebugTextOnTiles::SetShowTileTexts(const bool bInShowTileIndexes, const bool bInShowCostToEnterTile,
	const bool bInShowCostFromStart, const bool bInShowMinimalCostToTarget, const bool bInShowSortOrder)
{
	bShowTileIndexes = bInShowTileIndexes;
	bShowCostToEnterTile = bInShowCostToEnterTile;
	bShowCostFromStart = bInShowCostFromStart;
	bShowMinimalCostToTarget = bInShowMinimalCostToTarget;
	bShowSortOrder = bInShowSortOrder;
	UpdateTextOnAllTiles();
}


// Called when the game starts or when spawned
void ADebugTextOnTiles::BeginPlay()
{
	Super::BeginPlay();
	const AActor* Visual = GetParentActor();
	Grid = Visual ? Cast<AGridInstance>(Visual->GetParentActor()) : nullptr;
	if (!Grid)
	{
		UE_LOG(LogTemp, Warning, TEXT("ADebugTextOnTiles::BeginPlay(): Grid not found in parent chain."));
		return;
	}

	Grid->OnTileDataUpdated.AddDynamic(this, &ADebugTextOnTiles::UpdateTextOnTile);
	Grid->OnGridDestroyed.AddDynamic(this, &ADebugTextOnTiles::ClearAllTextActors);
	Grid->OnGridGenerated.AddUniqueDynamic(this, &ADebugTextOnTiles::UpdateTextOnAllTiles);

	BindPathfinding();
	UpdateTextOnAllTiles();
}

void ADebugTextOnTiles::BindPathfinding()
{
	AGridPathfinding* const Pathfinding = Grid ? Grid->GetGridPathfinding() : nullptr;
	if (!Pathfinding)
	{
		// The grid hasn't created its pathfinding yet (BeginPlay order isn't guaranteed): retry next tick.
		GetWorldTimerManager().SetTimerForNextTick(this, &ADebugTextOnTiles::BindPathfinding);
		return;
	}

	Pathfinding->OnPathfindingDataUpdated.AddUniqueDynamic(this, &ADebugTextOnTiles::UpdateTextOnTile);
	Pathfinding->OnPathfindingDataCleared.AddUniqueDynamic(this, &ADebugTextOnTiles::UpdateTextOnAllTiles);
}
