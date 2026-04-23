#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "WinWidget.generated.h"

/**
 * @class UWinWidget
 *
 * The victory screen widget displayed when the player reaches AGoalZone.
 *
 * The C++ class is intentionally minimal — it declares the BlueprintImplementableEvent
 * that AGoalZone calls, while all visual behaviour (animations, restart button, text)
 * is implemented in the Blueprint subclass. This follows the C++/Blueprint split where
 * C++ defines the contract and Blueprint handles the presentation.
 */
UCLASS()
class OBSTACLEASSAULT_API UWinWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/**
	 * Called by AGoalZone when the player overlaps the goal trigger volume.
	 * Implemented in Blueprint to show the win screen animation and UI elements.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Game")
	void OnGoalZoneReached();
};
