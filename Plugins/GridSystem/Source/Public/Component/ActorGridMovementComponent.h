// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ActorGridMovementComponent.generated.h"


UENUM(BlueprintType)
enum class EGridMovementType : uint8
{
	Walk,
	Push,
	Teleport,
};

UENUM(BlueprintType)
enum class EMovementRotationMode : uint8
{
	FaceMovementDirection,
	KeepRotation,
	FaceOppositeDirection
};

UENUM(BlueprintType)
enum class EGridMovementPhase : uint8
{
	None,
	FollowPath,
	BumpOut,
	BumpBack
};

/** Settings that control how an actor follow a path on the grid, including how handling the bump toward an obstacle. */
USTRUCT(BlueprintType)
struct FPathMovementParams
{
	GENERATED_BODY()

	/** Time taken to travel one path tile, in seconds. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float SecondsPerWorldTileLocation = 0.2f;
	
	/** How the actor rotates while moving. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	EMovementRotationMode RotationMode = EMovementRotationMode::FaceMovementDirection;
	
	/** Speed of the rotation */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	float RotationInterpSpeed = 10.f;
	
	/** If true, the actor keeps its current Z and ignores the height of the path points. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bKeepActorZ = true;

	/** If true, teleports the actor directly to the end of the movement, skipping all phases. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite)
	bool bFinishImmediately = false;
	
	/** Distance the actor travels toward the obstacle during a bump. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement | Bump", meta=(ClampMin="0", Units="cm"))
	float BumpDistance = 35.f;

	/** Time taken to move from the rest location to the contact location. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement | Bump", meta=(ClampMin="0.01", Units="s"))
	float BumpOutDuration = 0.07f;

	/** Time taken to return from the contact location to the rest location. */
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement | Bump", meta=(ClampMin="0.01", Units="s"))
	float BumpBackDuration = 0.18f;
	
};


DECLARE_MULTICAST_DELEGATE_OneParam(FOnActorGridMovementFinishedSignature, bool);
DECLARE_MULTICAST_DELEGATE_OneParam(FOnGridMovementImpactSignature, FVector);

UCLASS(ClassGroup = (Grid), meta = (BlueprintSpawnableComponent))
class GRIDSYSTEM_API UActorGridMovementComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	// Sets default values for this component's properties
	UActorGridMovementComponent();

	/**
	 * Start the movement along the path
	 * 
	 * @param InWorldPath Current grid path translated into world one.
	 * @param InParams Settings for the path movement (e.g. speed, rotation, easing).
	 * @return Returns false if the path is empty, the owner is invalid, or a Walk is requested while a Forced movement is playing. Otherwise cancels the current movement (broadcast false) and starts the new one.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Movement")
	bool StartPathMovement(const TArray<FVector>& InWorldPath, const FPathMovementParams& InParams);

	/**
	 * Start the push movement which is a forced movement. At the end of the push movement, if it were an obstacle, then we apply a small bump animation.
	 * 
	 * @param InWorldPath Current grid path translated into world one.
	 * @param InParams Settings for the push movement (e.g. speed, rotation, easing, bump distance, bump out duration, bump back duration).
	 * @param InBumpDirection Direction of the bump if it were an obstacle.
	 * @return Returns false if the path is empty, the owner is invalid, or a Walk is requested while a Forced movement is playing. Otherwise cancels the current movement (broadcast false) and starts the new one.
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Movement")
	bool StartPushMovement(const TArray<FVector>& InWorldPath, const FPathMovementParams& InParams, const FVector& InBumpDirection);

	/**
	 * Teleport the owner to the destination. Ignoring all the params.
	 * 
	 * @param TileInWorld Location to be teleported
	 * @return True if the teleportation succeeded. 
	 */
	UFUNCTION(BlueprintCallable, Category="Grid | Movement")
	bool TeleportToDestination(const FVector& TileInWorld);
	
	/**
	 * Cancel the current movement.
	 */
	void CancelMovement();

	/**
	 * Teleport directly the actor to the destination
	 */
	void FinishImmediately();

	/**
	 * Check if there is a current movement.
	 * 
	 * @return Returns True if there is a current active movement.
	 */
	UFUNCTION(BlueprintPure, Category="Grid|Movement")
	bool IsMoving() const { return Phase != EGridMovementPhase::None; }

	/**
	 * Check if there is a current pushed movement.
	 * 
	 * @return Returns True if there is a current pushed movement.
	 */
	UFUNCTION(BlueprintPure, Category="Grid|Movement")
	bool IsPushed() const { return IsMoving() && ActiveMovementType == EGridMovementType::Push; }

	/**
	 * Get the current active movement type in the moving process.
	 * 
	 * @return Returns the current movement type.
	 */
	UFUNCTION(BlueprintPure, Category="Grid|Movement")
	EGridMovementType GetActiveMovementType() const { return ActiveMovementType; }

	// Broadcast when the movement is finished
	FOnActorGridMovementFinishedSignature OnMovementFinished;

	// Broadcast when there is an obstacle in the path that need to feedback a bump.
	FOnGridMovementImpactSignature OnMovementImpact;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;
	
private:
	/**
	 * Starts moving the actor along a world-space path on the grid.
	 * 
	 * @param InWorldPath Current grid path translated into world one.
	 * @param InParams Settings for the path movement (e.g. speed, rotation, easing)
	 * @param InType Kind of grid movement to perform, which determines how the path is played.
	 * @param InBumpDirection World-space direction of the bump against an obstacle or unit. Pass FVector::ZeroVector if there is no obstacle.
	 * @return True if the movement started, false if the request was rejected (e.g. invalid or empty path).
	 */
	bool BeginMovement(const TArray<FVector>& InWorldPath, const FPathMovementParams& InParams, EGridMovementType InType, const FVector& InBumpDirection);

	/**
	* Advances the owner along the current path by one frame, interpolating its location between path points.
	 * 
	 * @param DeltaTime Time elapsed since the last frame, in seconds.
	 * @param Owner Actor to move.
	 */
	void UpdateFollowPath(float DeltaTime, AActor& Owner);

	/**
	 * Advances the bump animation by one frame, moving the owner into the obstacle along the bump direction.
	 * 
	 * @param DeltaTime Time elapsed since the last frame, in seconds.
	 * @param Owner Actor performing the bump.
	 */
	void UpdateBump(float DeltaTime, AActor& Owner);
	
	/**
	 * Rotates the owner toward the given direction, according to the configured rotation type.
	 * 
	 * @param Owner Current owner to be rotated
	 * @param Direction Direction of the rotation.
	 * @param DeltaTime Time elapsed since the last frame, in seconds.
	 */
	void UpdateRotation(AActor& Owner, FVector Direction, float DeltaTime) const;

	void OnPathCompleted();

	/**
	 * Try to start the bumping phase only if there was a bump direction and a bump distance set in the params.
	 * 
	 * @param Owner Current owner to be bumped.
	 * @return True if the bump started successfully
	 */
	bool TryStartBump(const AActor& Owner);

	void SetOwnerLocation(AActor& Owner, FVector Location) const;

	/**
	 * Computes where the owner makes contact with the obstacle, by offsetting the rest location
	 * along the bump direction by the bump distance.
	 *
	 * @param RestLocation Location the owner returns to after the bump.
	 * @return World-space contact location between the owner and the obstacle.
	 */
	FVector ComputeContactLocation(const FVector& RestLocation) const;
	
	void StopMovement(bool bCompleted);

	TArray<FVector> Path;
	FPathMovementParams Params;
	
	// Unset = no bump.
	TOptional<FVector> BumpDirection;
	
	EGridMovementPhase Phase = EGridMovementPhase::None;
	EGridMovementType ActiveMovementType = EGridMovementType::Walk;

	/** Start location of the path tile being traversed. */
	FVector WorldTileStartLocation = FVector::ZeroVector;
	
	/** Location to returns after the bump. */
	FVector BumpRestLocation = FVector::ZeroVector;
	
	/** Farthest location reached during the bump, where the owner contacts the obstacle. */
	FVector BumpPeakLocation = FVector::ZeroVector;

	float PhaseElapsed = 0.f;
	float FixedZ = 0.f;
	int32 NextPointIndex = 0;
};
