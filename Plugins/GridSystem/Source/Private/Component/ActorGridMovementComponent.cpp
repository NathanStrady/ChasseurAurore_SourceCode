// Fill out your copyright notice in the Description page of Project Settings.


#include "Component/ActorGridMovementComponent.h"

UActorGridMovementComponent::UActorGridMovementComponent()
{
	PrimaryComponentTick.bCanEverTick = true;
	PrimaryComponentTick.bStartWithTickEnabled = false;
}

bool UActorGridMovementComponent::StartPathMovement(const TArray<FVector>& InWorldPath, const FPathMovementParams& InParams)
{
	return BeginMovement(InWorldPath, InParams, EGridMovementType::Walk, FVector::ZeroVector);
}

bool UActorGridMovementComponent::StartPushMovement(const TArray<FVector>& InWorldPath,
	const FPathMovementParams& InParams, const FVector& InBumpDirection)
{
	return BeginMovement(InWorldPath, InParams, EGridMovementType::Push, InBumpDirection);
}

bool UActorGridMovementComponent::TeleportToDestination(const FVector& TileInWorld)
{
	AActor* const Owner = GetOwner();
	if (!IsValid(Owner))
	{
		return false;
	}
	
	const FVector Destination(TileInWorld.X, TileInWorld.Y, Owner->GetActorLocation().Z);
	Owner->SetActorLocation(Destination, false, nullptr, ETeleportType::TeleportPhysics);
	
	StopMovement(false);
	return true;
}

void UActorGridMovementComponent::CancelMovement()
{
	if (IsMoving())
	{
		StopMovement(false);
	}
}

void UActorGridMovementComponent::FinishImmediately()
{
	if (!IsMoving())
	{
		return;
	}

	FVector RestLocation = FVector::ZeroVector;
	if (AActor* const Owner = GetOwner(); IsValid(Owner))
	{
		const bool bInBump = Phase == EGridMovementPhase::BumpOut || Phase == EGridMovementPhase::BumpBack;
		RestLocation = bInBump ? BumpRestLocation : (Path.IsEmpty() ? Owner->GetActorLocation() : Path.Last());
		SetOwnerLocation(*Owner, RestLocation);
	}
	
	if (BumpDirection.IsSet() && Phase != EGridMovementPhase::BumpBack)
	{
		OnMovementImpact.Broadcast(ComputeContactLocation(RestLocation));
	}

	StopMovement(true);
}


void UActorGridMovementComponent::TickComponent(float DeltaTime, ELevelTick TickType,
	FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);
	
	if (!IsMoving())
	{
		SetComponentTickEnabled(false);
		return;
	}

	AActor* const Owner = GetOwner();
	if (!IsValid(Owner))
	{
		StopMovement(false);
		return;
	}

	switch (Phase)
	{
	case EGridMovementPhase::FollowPath:
		UpdateFollowPath(DeltaTime, *Owner);
		break;

	case EGridMovementPhase::BumpOut:
	case EGridMovementPhase::BumpBack:
		UpdateBump(DeltaTime, *Owner);
		break;

	default:
		break;
	}
}

bool UActorGridMovementComponent::BeginMovement(const TArray<FVector>& InWorldPath, const FPathMovementParams& InParams,
	EGridMovementType InType, const FVector& InBumpDirection)
{
	const AActor* const Owner = GetOwner();
	if (!IsValid(Owner))
	{
		return false;
	}
	
	const FVector FlatBumpDirection = InBumpDirection.GetSafeNormal2D();
	const bool bHasImpact = !FlatBumpDirection.IsNearlyZero();
	
	if (InWorldPath.IsEmpty() && !bHasImpact)
	{
		return false;
	}
	
	if (InType == EGridMovementType::Walk && IsPushed())
	{
		return false;
	}

	if (IsMoving())
	{
		FinishImmediately();
	}

	Path = InWorldPath;
	Params = InParams;
	Params.SecondsPerWorldTileLocation = FMath::Max(Params.SecondsPerWorldTileLocation, 0.01f);
	Params.BumpOutDuration = FMath::Max(Params.BumpOutDuration, 0.01f);
	Params.BumpBackDuration = FMath::Max(Params.BumpBackDuration, 0.01f);

	ActiveMovementType = InType;
	BumpDirection = bHasImpact ? TOptional<FVector>(FlatBumpDirection) : TOptional<FVector>();
	WorldTileStartLocation = Owner->GetActorLocation();
	FixedZ = WorldTileStartLocation.Z;
	PhaseElapsed = 0.f;
	NextPointIndex = 0;
	Phase = EGridMovementPhase::FollowPath;

	if (Params.bFinishImmediately)
	{
		FinishImmediately();
		return true;
	}

	if (Path.IsEmpty())
	{
		OnPathCompleted();
	}

	if (IsMoving())
	{
		SetComponentTickEnabled(true);
	}
	return true;
}

void UActorGridMovementComponent::UpdateFollowPath(float DeltaTime, AActor& Owner)
{
	if (!Path.IsValidIndex(NextPointIndex))
	{
		OnPathCompleted();
		return;
	}
	
	// Copy the target point for keeping it safe.
	const FVector Target = Path[NextPointIndex];
	PhaseElapsed += DeltaTime;

	// Progress along the current tile, from 0 to 1
	const float Alpha = FMath::Clamp(PhaseElapsed / Params.SecondsPerWorldTileLocation, 0.f, 1.f);
	
	// Move the owner by interpolation the tile location onto the target location.
	SetOwnerLocation(Owner, FMath::Lerp(WorldTileStartLocation, Target, Alpha));
	
	// Face the direction of travel
	UpdateRotation(Owner, Target - WorldTileStartLocation, DeltaTime);

	// Movement is over, we can pass to the next target.
	if (Alpha >= 1.f)
	{
		// Carry the extra time over to the next one.
		PhaseElapsed -= Params.SecondsPerWorldTileLocation;
		
		// Set the next starting point.
		WorldTileStartLocation = Target;
		if (!Path.IsValidIndex(++NextPointIndex))
		{
			OnPathCompleted();
		}
	}
}

void UActorGridMovementComponent::UpdateBump(float DeltaTime, AActor& Owner)
{
	PhaseElapsed += DeltaTime;

	// Lunge from the rest location toward the obstacle.
	if (Phase == EGridMovementPhase::BumpOut)
	{
		const float Alpha = FMath::Clamp(PhaseElapsed / Params.BumpOutDuration, 0.f, 1.f);
		
		// Fast start then slowing down when the owner reaches the contact point.
		SetOwnerLocation(Owner, FMath::InterpEaseOut(BumpRestLocation, BumpPeakLocation, Alpha, 2.f));

		// We have reached the contact, switch to the return phase and notify the impact to the listeners.
		if (Alpha >= 1.f)
		{
			Phase = EGridMovementPhase::BumpBack;
			PhaseElapsed = 0.f;
			OnMovementImpact.Broadcast(BumpPeakLocation);
		}
		return;
	}

	// Calculate the return from the contact point to the location speed by using the duration.
	const float Alpha = FMath::Clamp(PhaseElapsed / Params.BumpBackDuration, 0.f, 1.f);
	SetOwnerLocation(Owner, FMath::InterpEaseInOut(BumpPeakLocation, BumpRestLocation, Alpha, 2.f));
	
	// Bump is over, we can end the movement.
	if (Alpha >= 1.f)
	{
		StopMovement(true);
	}
}

void UActorGridMovementComponent::OnPathCompleted()
{
	const AActor* const Owner = GetOwner();
	if (IsValid(Owner) && TryStartBump(*Owner))
	{
		return;
	}
	
	if (BumpDirection.IsSet())
	{
		OnMovementImpact.Broadcast(ComputeContactLocation(IsValid(Owner) ? Owner->GetActorLocation() : FVector::ZeroVector));
	}

	StopMovement(true);
}

bool UActorGridMovementComponent::TryStartBump(const AActor& Owner)
{
	if (!BumpDirection.IsSet() || Params.BumpDistance <= 0.f)
	{
		return false;
	}

	BumpRestLocation = Owner.GetActorLocation();
	BumpPeakLocation = ComputeContactLocation(BumpRestLocation);

	Phase = EGridMovementPhase::BumpOut;
	PhaseElapsed = 0.f;
	return true;
}

void UActorGridMovementComponent::SetOwnerLocation(AActor& Owner, FVector Location) const
{
	if (Params.bKeepActorZ)
	{
		Location.Z = FixedZ;
	}
	Owner.SetActorLocation(Location);
}

void UActorGridMovementComponent::UpdateRotation(AActor& Owner, FVector Direction, float DeltaTime) const
{
	if (Params.RotationMode == EMovementRotationMode::KeepRotation)
	{
		return;
	}

	Direction.Z = 0.f;
	if (Direction.IsNearlyZero())
	{
		return;
	}

	if (Params.RotationMode == EMovementRotationMode::FaceOppositeDirection)
	{
		Direction = -Direction;
	}

	Owner.SetActorRotation(FMath::RInterpTo(Owner.GetActorRotation(), Direction.Rotation(), DeltaTime, Params.RotationInterpSpeed));
}

FVector UActorGridMovementComponent::ComputeContactLocation(const FVector& RestLocation) const
{
	return BumpDirection.IsSet() ? RestLocation + BumpDirection.GetValue() * Params.BumpDistance : RestLocation;
}

void UActorGridMovementComponent::StopMovement(const bool bCompleted)
{
	const bool bWasMoving = IsMoving();
	Phase = EGridMovementPhase::None;
	Path.Reset();
	BumpDirection.Reset();
	PhaseElapsed = 0.f;
	NextPointIndex = 0;
	SetComponentTickEnabled(false);

	if (bWasMoving)
	{
		OnMovementFinished.Broadcast(bCompleted);
	}
}

