#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "MovingPlatform.generated.h"

/**
 * @class AMovingPlatform
 *
 * An obstacle actor that combines linear back-and-forth movement with optional
 * continuous rotation, fully configurable from the Blueprint Details panel.
 *
 * Movement:
 *   The platform travels from its spawn location along the Velocity direction vector
 *   until it has covered MaxMovementDistance, then snaps StartLocation forward and
 *   reverses Velocity. This produces clean, deterministic oscillation without drift —
 *   snapping StartLocation prevents cumulative floating-point error from causing
 *   the reversal point to shift over time.
 *
 * Rotation:
 *   AngularVelocity is applied as a local-space delta rotation every tick via
 *   AddActorLocalRotation(). This is independent of the translation movement,
 *   so any combination of moving and spinning is supported.
 *
 * Designer interface:
 *   - Velocity:            Direction and speed of linear movement (cm/s per axis).
 *   - MaxMovementDistance: Distance from start to reversal point, in cm.
 *   - AngularVelocity:     Rotation speed in degrees/second per axis (local space).
 */
UCLASS()
class OBSTACLEASSAULT_API AMovingPlatform : public AActor
{
	GENERATED_BODY()

public:
	AMovingPlatform();

	// ~ AActor interface
	virtual void Tick(float DeltaTime) override;
	// ~ End AActor interface

protected:
	// ~ AActor interface
	virtual void BeginPlay() override;
	// ~ End AActor interface

private:
	// ── Linear Movement ───────────────────────────────────────────────────

	/**
	 * Advances the platform along Velocity each tick.
	 * Reverses direction when MaxMovementDistance is reached.
	 *
	 * @param DeltaTime  Frame delta time in seconds.
	 */
	void MovePlatform(float DeltaTime);

	/**
	 * Returns true if the platform has travelled MaxMovementDistance from StartLocation.
	 * Also updates CurrentMovementDistance as a side effect.
	 */
	bool ShouldChangeMovementDirection();

	/**
	 * World-space velocity of the platform in cm/s.
	 * Direction determines the movement axis; magnitude determines speed.
	 * Default moves along +X at 100 cm/s.
	 */
	UPROPERTY(EditAnywhere, Category = "Movement")
	FVector Velocity{ 100.0f, 0.0f, 0.0f };

	/**
	 * World-space location used as the current reversal reference point.
	 * Initialized to the actor's spawn location in BeginPlay().
	 * Advances each reversal to prevent cumulative drift.
	 */
	FVector StartLocation{ FVector::ZeroVector };

	/** Maximum travel distance from StartLocation before direction reverses, in cm. */
	UPROPERTY(EditAnywhere, Category = "Movement")
	float MaxMovementDistance{ 100.0f };

	/** Distance travelled from StartLocation in the current direction. Updated each tick. */
	float CurrentMovementDistance{ 0.0f };

	// ── Rotation ──────────────────────────────────────────────────────────

	/**
	 * Applies AngularVelocity as a local-space delta rotation each tick.
	 *
	 * @param DeltaTime  Frame delta time in seconds.
	 */
	void RotatePlatform(float DeltaTime);

	/**
	 * Local-space rotation speed in degrees/second per axis.
	 * Applied independently of linear movement.
	 * Default is zero (no rotation).
	 */
	UPROPERTY(EditAnywhere, Category = "Rotation")
	FRotator AngularVelocity{ FRotator::ZeroRotator };
};
