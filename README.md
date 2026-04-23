# ue5-obstacle-assault

A UE5 C++ third-person obstacle course prototype where the player must navigate moving platforms and hazards to reach the end of the level. Built on the Unreal third-person template with four custom C++ classes implementing the obstacle, trigger, and UI systems.

Based on the Udemy course [Unreal Engine 5: The Ultimate Game Developer Course](https://www.udemy.com/course/unrealcourse/), with architectural improvements, defensive programming patterns, and full Doxygen documentation applied.

📺 [Demo Video](https://www.youtube.com/watch?v=gVhNcSGAKfI) &nbsp;|&nbsp; 📝 [Blog Post](https://nbertoa.wordpress.com/2023/05/16/unreal-5-c-obstacle-assault/) &nbsp;|&nbsp; 📖 [Learning Source](https://www.udemy.com/course/unrealcourse/)

---

## Features

- Moving platforms with configurable linear oscillation and independent rotation
- Kill zone and goal zone triggers with tag-based player detection
- `BlueprintImplementableEvent` UI contract — C++ fires the event, Blueprint handles the presentation
- Custom `LogObstacleAssault` log category throughout

---

## Architecture

```
AMovingPlatform  (AActor)
  Tick()
    MovePlatform()   — oscillates between StartLocation and StartLocation + Velocity direction
                       reversal snaps StartLocation forward to prevent cumulative drift
    RotatePlatform() — AddActorLocalRotation(AngularVelocity * DeltaTime) each tick

AGoalZone  (AActor)
  BeginPlay() — creates UWinWidget and adds it to viewport
  OnBeginOverlap() — if OtherActor has tag "Player" → WinWidget->OnGoalZoneReached()

AKillZone  (AActor)
  BeginPlay() — creates UDeathWidget and adds it to viewport
  OnBeginOverlap() — if OtherActor has tag "Player" → DeathWidget->OnDeathZoneReached()

UWinWidget  (UUserWidget)
  OnGoalZoneReached() — BlueprintImplementableEvent (visual logic in BP subclass)

UDeathWidget  (UUserWidget)
  OnDeathZoneReached() — BlueprintImplementableEvent (visual logic in BP subclass)
```

---

## Key Design Decisions

**Drift-free platform reversal** — `AMovingPlatform::MovePlatform()` snaps `StartLocation` forward to the exact reversal point before inverting `Velocity`. Without this, the distance check uses accumulated `SetActorLocation()` positions which carry floating-point error each frame. Over time the reversal point shifts, causing the platform to travel slightly different distances each pass. Snapping `StartLocation` resets the reference to a clean known position every cycle.

**`AddActorLocalRotation()` for spinning** — Rotation is applied in local space rather than world space. This means a tilted platform spins around its own axes rather than the world axes, which is what players expect and what looks correct for angled or wall-mounted obstacles. Movement and rotation are applied independently each tick so any combination works without interaction.

**Tag-based player detection** — `AGoalZone` and `AKillZone` check `OtherActor->ActorHasTag("Player")` rather than casting to a specific character class. This decouples the trigger actors from the character implementation — swapping the character class, using a Blueprint-only character, or testing with a placeholder pawn all work without modifying the zone actors.

**Widget created at `BeginPlay`, not on overlap** — Both zones create their widget instance in `BeginPlay()` and add it to the viewport immediately. The widget starts invisible (controlled by the Blueprint animation). Creating it on overlap instead would introduce a one-frame delay between the collision and the widget appearing, and would make the Blueprint initialization sequence harder to reason about.

**`BlueprintImplementableEvent` for UI** — `UWinWidget::OnGoalZoneReached()` and `UDeathWidget::OnDeathZoneReached()` are declared in C++ but implemented entirely in Blueprint. C++ defines the contract (when the event fires and what triggers it); Blueprint handles all visual presentation (animations, button wiring, sound). This split keeps UI iteration fast — designers can change the death screen without touching C++.

---

## Improvements vs. Original Course Code

| Location | Change |
|---|---|
| `ObstacleAssault.h` | Added `DECLARE_LOG_CATEGORY_EXTERN(LogObstacleAssault)` — single include gives all files the custom log category |
| `ObstacleAssault.Build.cs` | Added `"UMG"` dependency — required for `UUserWidget`; omitting it causes link errors in clean builds |
| `MovingPlatform.cpp` | Added comment explaining why `StartLocation` is snapped before reversing (prevents cumulative drift) |
| `GoalZone.cpp` / `KillZone.cpp` | `check()` on widget class replaced with `ensureMsgf()` with actionable message ("assign it in the Blueprint defaults") |
| All files | `LogTemp` replaced with custom `LogObstacleAssault` category |
| All files | Raw UPROPERTY pointers upgraded to `TObjectPtr<T>` |

---

## Engine Version

Unreal Engine **5.0**

---

## Repository Structure

```
ObstacleAssault.uproject
Config/
Source/ObstacleAssault/
  ObstacleAssault.Build.cs
  ObstacleAssault.h / .cpp
  MovingPlatform.h / .cpp
  GoalZone.h / .cpp
  KillZone.h / .cpp
  WinWidget.h / .cpp
  DeathWidget.h / .cpp
```
