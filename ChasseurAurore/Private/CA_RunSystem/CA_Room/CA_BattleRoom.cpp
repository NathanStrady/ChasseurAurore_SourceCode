// Fill out your copyright notice in the Description page of Project Settings.


#include "CA_RunSystem/CA_Room/CA_BattleRoom.h"
#include "CA_BattleSystem/CA_BattleManager/CA_Battle/CA_Battle.h"
#include "CA_BattleSystem/CA_BattleManager/CA_BattleManager.h"
#include "Component/ActorGridMovementComponent.h"
#include "Grid/GridInstance.h"
#include "Utils/GridUtilities.h"

// Sets default values
ACA_BattleRoom::ACA_BattleRoom()
{
	ChildActor_GridComponent = CreateDefaultSubobject<UChildActorComponent>(TEXT("ChildActor_GridComponent"));
	ChildActor_GridComponent->SetupAttachment(Root);
	ChildActor_GridComponent->SetChildActorClass(AGridInstance::StaticClass());
}

void ACA_BattleRoom::StartEncounter()
{
	if (IsChildActor())
	{
		return;
	}

	// TODO Nathan Strady : Temporary, the battlers should be provided by the encounter data.
	if (!ensureMsgf(!DebugSurvivorSpawns.IsEmpty() || !DebugMonsterSpawns.IsEmpty(),
		TEXT("ACA_BattleRoom::StartEncounter() : Debug spawns are not set on %s."), *GetNameSafe(this)))
	{
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	TArray<ACA_Battler*> Battlers;
	TMap<ACA_Battler*, FIntPoint> SpawnTiles;
	
	SpawnBattlers(DebugSurvivorSpawns, Battlers, SpawnTiles);
	SpawnBattlers(DebugMonsterSpawns, Battlers, SpawnTiles);
	BattleManager->CreateBattle(Battlers, Grid, nullptr, 1, SpawnTiles);
}

void ACA_BattleRoom::BeginPlay()
{
	Super::BeginPlay();
	Grid = ChildActor_GridComponent
		? Cast<AGridInstance>(ChildActor_GridComponent->GetChildActor())
		: nullptr;
	
	if (ensureMsgf(IsValid(Grid), TEXT("ACA_BattleRoom::BeginPlay() : Grid child actor is invalid on %s."), *GetNameSafe(this)))
	{
		Grid->RebuildGrid();
	}
	
	BattleManager = GetWorld()->GetSubsystem<UCA_BattleManager>();
	checkf(BattleManager, TEXT("ACA_BattleManager::BeginPlay() : BattleManager is invalid."));
	
	BattleManager->OnBattleCreated.AddDynamic(this, &ACA_BattleRoom::InternalBattleCreated);
	BattleManager->OnBattleDestroyed.AddDynamic(this, &ACA_BattleRoom::InternalBattleDestroyed);
	
	StartEncounter();
}

void ACA_BattleRoom::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	if (IsValid(BattleManager))
	{
		BattleManager->OnBattleCreated.RemoveDynamic(this, &ACA_BattleRoom::InternalBattleCreated);
		BattleManager->OnBattleDestroyed.RemoveDynamic(this, &ACA_BattleRoom::InternalBattleDestroyed);
		BattleManager->OnBattlerAdded.RemoveDynamic(this, &ACA_BattleRoom::InternalBattlerAdded);
		BattleManager->OnBattlerMoved.RemoveDynamic(this, &ACA_BattleRoom::InternalBattlerMoved);
		BattleManager->OnBattlerRemoved.RemoveDynamic(this, &ACA_BattleRoom::InternalBattlerRemoved);
	}
	
	ActiveBattle = nullptr;
	Super::EndPlay(EndPlayReason);
}

void ACA_BattleRoom::SpawnBattlers(const TArray<FDebugBattlerSpawn>& Spawns, TArray<ACA_Battler*>& OutBattlers,
	TMap<ACA_Battler*, FIntPoint>& OutSpawnTiles) const
{
	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	for (const FDebugBattlerSpawn& Spawn : Spawns)
	{
		if (!Spawn.BattlerClass)
		{
			continue;
		}

		ACA_Battler* const Battler = GetWorld()->SpawnActor<ACA_Battler>(Spawn.BattlerClass, Grid->GetActorLocation(), FRotator::ZeroRotator, Params);
		if (!Battler)
		{
			continue;
		}

		OutBattlers.Add(Battler);
		OutSpawnTiles.Add(Battler, Spawn.ToIntPoint());
	}
}

void ACA_BattleRoom::InternalBattleCreated(UCA_Battle* Battle)
{
	if (!IsValid(Battle))
	{
		return;
	}
	ActiveBattle = Battle;
	BattleManager->OnBattlerAdded.AddDynamic(this, &ACA_BattleRoom::InternalBattlerAdded);
	BattleManager->OnBattlerRemoved.AddDynamic(this, &ACA_BattleRoom::InternalBattlerRemoved);
	BattleManager->OnBattlerMoved.AddDynamic(this, &ACA_BattleRoom::InternalBattlerMoved);
}

void ACA_BattleRoom::InternalBattleDestroyed(UCA_Battle* Battle)
{
	if (!IsValid(Battle))
	{
		return;
	}
	BattleManager->OnBattlerAdded.RemoveDynamic(this, &ACA_BattleRoom::InternalBattlerAdded);
	BattleManager->OnBattlerRemoved.RemoveDynamic(this, &ACA_BattleRoom::InternalBattlerRemoved);
	BattleManager->OnBattlerMoved.RemoveDynamic(this, &ACA_BattleRoom::InternalBattlerMoved);
	if (ActiveBattle == Battle)
	{
		ActiveBattle = nullptr;
	}
}

void ACA_BattleRoom::InternalBattlerAdded(ACA_Battler* Battler, const FIntPoint& Index)
{
	FVector Location;
	Grid->GetTileWorldLocationFromIndexPosition(Index, Location);
	Location.Z += Battler->GetGroundOffset();
	Battler->SetActorLocation(Location);
}

void ACA_BattleRoom::InternalBattlerMoved(const ACA_Battler* Battler, const FMovementResult& MovementResult)
{
	UActorGridMovementComponent* const MovementComponent  = IsValid(Battler) ? Battler->FindComponentByClass<UActorGridMovementComponent>() : nullptr;
	
	if (!MovementComponent)
	{
		return;
	}
	
	const TArray<FVector> WorldPath = UGridUtilities::GetWorldPathFromTiles(Grid, MovementResult.ValidPath);
	switch (MovementResult.MovementType)
	{
		case EGridMovementType::Walk:
			ensure(MovementComponent->StartPathMovement(WorldPath, WalkMovementParams));
			break;

		case EGridMovementType::Push:
			{
				FVector BumpDirection = FVector::ZeroVector;
				if (MovementResult.bWasBlocked)
				{
					const FIntPoint StopIndex = Battler->GetIndex();
					const FIntPoint Step = MovementResult.ImpactLocation - StopIndex;

					if (!UGridUtilities::GetWorldStepDirection(Grid, StopIndex, Step, BumpDirection) && !WorldPath.IsEmpty())
					{
						BumpDirection = WorldPath.Last() - Battler->GetActorLocation();
					}
				}

				ensure(MovementComponent->StartPushMovement(WorldPath, PushMovementParams, BumpDirection));
				break;
			}
		
		case EGridMovementType::Teleport:
			{
				ensure(MovementComponent->TeleportToDestination(WorldPath.Last()));
				break;
			}
		default:
			ensureMsgf(false, TEXT("%s::InternalBattlerMoved(): Unknown movement type %d"), *GetNameSafe(this), static_cast<int32>(MovementResult.MovementType));
			break;
	}
}

void ACA_BattleRoom::InternalBattlerRemoved(ACA_Battler* Battler)
{
	Battler->Destroy();
}

void ACA_BattleRoom::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	Grid = ChildActor_GridComponent
		? Cast<AGridInstance>(ChildActor_GridComponent->GetChildActor())
		: nullptr;
	
#if WITH_EDITOR
	PreviewGrid();
#endif
}

#if WITH_EDITOR
void ACA_BattleRoom::PostEditMove(const bool bFinished)
{
	Super::PostEditMove(bFinished);
	if (bFinished)
	{
		PreviewGrid();
	}
}

void ACA_BattleRoom::PreviewGrid()
{
	Grid = ChildActor_GridComponent ? Cast<AGridInstance>(ChildActor_GridComponent->GetChildActor()) : nullptr;
	if (IsValid(Grid))
	{
		Grid->PreviewGridInEditor();
	}
}
#endif

