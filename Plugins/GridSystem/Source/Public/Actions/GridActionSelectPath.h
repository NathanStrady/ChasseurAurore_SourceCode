#pragma once

#include "CoreMinimal.h"
#include "GridActionSelectTile.h"
#include "GridActionSelectPath.generated.h"

class AGridPathfinding;

/** The player picks a destination: the path from the origin is previewed on hover, and its tiles are added to SelectedTiles on click. */
UCLASS(Blueprintable, EditInlineNew, DefaultToInstanced, meta=(DisplayName="Grid Action: Select Path"))
class GRIDSYSTEM_API UGridActionSelectPath : public UGridActionSelectTile
{
	GENERATED_BODY()

public:
	UGridActionSelectPath(const FObjectInitializer& ObjectInitializer);

	UFUNCTION(BlueprintCallable, Category="Grid | Actions")
	void SetMaxPathLength(int32 InMaxPathLength);

	UFUNCTION(BlueprintCallable, Category="Grid | Actions")
	void SetOrigin(const FIntPoint& InOrigin);

protected:
	virtual void InternalSelect(UGridInteractionComponent* InOwner, AGridInstance* const InGrid, const FGridActionContext& InContext) override;
	virtual void InternalDeselect() override;
	virtual void InternalHoveredTileChanged(const FIntPoint& InHoveredTile) override;
	virtual void InternalExecute(const FIntPoint& Index) override;

	/** A tile is selectable if it is reachable (and not the origin). */
	virtual bool IsTileSelectable_Implementation(const FIntPoint& Tile) const override;

	/** Maximum path cost. Negative value means: use the context's MaxPathCost. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Select Path")
	int32 MaxPathLength = -1;

private:
	AGridPathfinding* GetPathfinding() const;

	void GenerateReachableTiles();
	void ShowPathTo(const FIntPoint& Target);
	void ClearPathDisplay();
	void ClearReachableDisplay();

	FIntPoint Origin = FIntPoint::NoneValue;
	TSet<FIntPoint> ReachableTiles;
	TArray<FIntPoint> DisplayedPath;
};