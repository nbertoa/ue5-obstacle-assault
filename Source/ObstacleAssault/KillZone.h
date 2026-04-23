#pragma once

#include "CoreMinimal.h"
#include "DeathWidget.h"
#include "GameFramework/Actor.h"
#include "KillZone.generated.h"

/**
 * @class AKillZone
 *
 * An invisible trigger volume placed at fall-off points and lethal obstacles.
 * When the player overlaps it, the death screen widget is activated.
 *
 * Mirrors AGoalZone in structure: tag-based player detection, widget created
 * at BeginPlay, event fired on overlap. The symmetry is intentional — both zones
 * are pure event dispatchers that delegate all presentation to their widget.
 */
UCLASS()
class OBSTACLEASSAULT_API AKillZone : public AActor
{
	GENERATED_BODY()

public:
	AKillZone();

	// ~ AActor interface
	virtual void Tick(float DeltaTime) override;
	// ~ End AActor interface

protected:
	// ~ AActor interface
	virtual void BeginPlay() override;
	// ~ End AActor interface

private:
	/** Overlap callback. Fires OnDeathZoneReached() if OtherActor has the "Player" tag. */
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

	// ── Death Widget ──────────────────────────────────────────────────────

	/**
	 * Creates the death widget and adds it to the viewport.
	 * Called in BeginPlay() so the widget is ready before any overlap can occur.
	 */
	void CreateAndShowDeathWidget();

	/** The widget class to instantiate. Set in the Blueprint subclass defaults. */
	UPROPERTY(EditDefaultsOnly, Category = "Settings")
	TSubclassOf<UDeathWidget> DeathWidgetClass;

	/** The live widget instance. Created once in BeginPlay(), never recreated. */
	TObjectPtr<UDeathWidget> DeathWidget;
};
