#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WinWidget.h"
#include "GoalZone.generated.h"

/**
 * @class AGoalZone
 *
 * An invisible trigger volume that detects the player reaching the end of the level
 * and activates the victory screen.
 *
 * The zone creates and shows UWinWidget at BeginPlay (hidden until triggered), then
 * calls UWinWidget::OnGoalZoneReached() when an actor tagged "Player" enters the box.
 * The widget is created at BeginPlay rather than on overlap so the Blueprint
 * implementation has time to finish any initialization before it is needed.
 *
 * Player detection uses the "Player" actor tag rather than a Cast<ACharacter> check.
 * This keeps the zone decoupled from a specific character class — any actor with
 * the "Player" tag activates the goal, useful for prototypes where the character
 * class may change frequently.
 */
UCLASS()
class OBSTACLEASSAULT_API AGoalZone : public AActor
{
	GENERATED_BODY()

public:
	AGoalZone();

	// ~ AActor interface
	virtual void Tick(float DeltaTime) override;
	// ~ End AActor interface

protected:
	// ~ AActor interface
	virtual void BeginPlay() override;
	// ~ End AActor interface

private:
	/** Overlap callback. Fires OnGoalZoneReached() if OtherActor has the "Player" tag. */
	UFUNCTION()
	void OnBeginOverlap(UPrimitiveComponent* OverlappedComponent,
	                    AActor* OtherActor,
	                    UPrimitiveComponent* OtherComp,
	                    int32 OtherBodyIndex,
	                    bool bFromSweep,
	                    const FHitResult& SweepResult);

	/** Root trigger volume. Sized and positioned in the Blueprint subclass. */
	UPROPERTY(EditAnywhere, Category = "Settings")
	TObjectPtr<class UBoxComponent> BoxCollision;

	// ── Win Widget ────────────────────────────────────────────────────────

	/**
	 * Creates the win widget and adds it to the viewport.
	 * Called in BeginPlay() so the widget is ready before the player arrives.
	 */
	void CreateAndShowWinWidget();

	/** The widget class to instantiate. Set in the Blueprint subclass defaults. */
	UPROPERTY(EditDefaultsOnly, Category = "Settings")
	TSubclassOf<UWinWidget> WinWidgetClass;

	/** The live widget instance. Created once in BeginPlay(), never recreated. */
	TObjectPtr<UWinWidget> WinWidget;
};
