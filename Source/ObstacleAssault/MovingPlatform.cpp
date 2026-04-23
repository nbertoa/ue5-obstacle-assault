#include "MovingPlatform.h"

#include "ObstacleAssault.h"

AMovingPlatform::AMovingPlatform()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AMovingPlatform::BeginPlay()
{
	Super::BeginPlay();

	// Capture spawn location as the initial reversal reference point.
	// All distance checks are relative to this, and it advances each reversal.
	StartLocation = GetActorLocation();
}

void AMovingPlatform::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	MovePlatform(DeltaTime);
	RotatePlatform(DeltaTime);
}

// ─── Linear Movement ──────────────────────────────────────────────────────────

void AMovingPlatform::MovePlatform(const float DeltaTime)
{
	if (ShouldChangeMovementDirection())
	{
		// Advance StartLocation to the exact reversal point before flipping velocity.
		// This prevents the distance check from immediately re-triggering next frame
		// and eliminates cumulative drift caused by per-frame floating-point error.
		StartLocation += Velocity.GetSafeNormal() * MaxMovementDistance;
		SetActorLocation(StartLocation);
		Velocity *= -1.0f;
	}
	else
	{
		const FVector NewLocation = GetActorLocation() + (Velocity * DeltaTime);
		SetActorLocation(NewLocation);
	}
}

bool AMovingPlatform::ShouldChangeMovementDirection()
{
	CurrentMovementDistance = FVector::Dist(StartLocation, GetActorLocation());
	return CurrentMovementDistance >= MaxMovementDistance;
}

// ─── Rotation ─────────────────────────────────────────────────────────────────

void AMovingPlatform::RotatePlatform(const float DeltaTime)
{
	// Local-space rotation: the platform spins around its own axes regardless of
	// its world orientation — useful for tilted or angled obstacles.
	AddActorLocalRotation(AngularVelocity * DeltaTime);
}
