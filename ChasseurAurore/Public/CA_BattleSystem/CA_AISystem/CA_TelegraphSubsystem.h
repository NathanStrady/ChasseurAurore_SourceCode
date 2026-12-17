// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Subsystems/WorldSubsystem.h"
#include "UObject/ObjectKey.h"
#include "CA_TelegraphSubsystem.generated.h"

class AGridInstance;

/**
 * Show enemy attack preview on the grid.
 */
UCLASS()
class CHASSEURAURORE_API UCA_TelegraphSubsystem : public UWorldSubsystem
{
	GENERATED_BODY()
	
public:
	void ShowTelegraph(const UObject* Owner, AGridInstance* GridInstance, const TArray<FIntPoint>& Tiles);
	void ClearTelegraph(const UObject* Owner); 
	
	bool IsTileThreatened(const FIntPoint& Tile) const { return TileRefCount.Contains(Tile); }
	
private:
	struct FOwnerTelegraph
	{
		TWeakObjectPtr<AGridInstance> Grid;
		TArray<FIntPoint> Tiles;
	};
	
	TMap<TObjectKey<UObject>, FOwnerTelegraph> TelegraphMap;
	TMap<FIntPoint, int32> TileRefCount;
};
