#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "DeathWidget.generated.h"

/**
 * @class UDeathWidget
 *
 * The death screen widget displayed when the player overlaps AKillZone.
 *
 * Follows the same C++/Blueprint split as UWinWidget: C++ declares the event contract,
 * Blueprint implements the visual presentation (fade animation, retry button, etc.).
 */
UCLASS()
class OBSTACLEASSAULT_API UDeathWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	/**
	 * Called by AKillZone when the player overlaps the kill trigger volume.
	 * Implemented in Blueprint to show the death screen animation and UI elements.
	 */
	UFUNCTION(BlueprintImplementableEvent, Category = "Game")
	void OnDeathZoneReached();
};
