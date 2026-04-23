#include "GoalZone.h"

#include "ObstacleAssault.h"
#include "Blueprint/UserWidget.h"
#include "Components/BoxComponent.h"

AGoalZone::AGoalZone()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	SetRootComponent(BoxCollision);
}

void AGoalZone::BeginPlay()
{
	Super::BeginPlay();

	// Create the widget at BeginPlay so the BP subclass has time to initialize
	// before OnGoalZoneReached() could ever be called.
	CreateAndShowWinWidget();

	if (ensureMsgf(IsValid(BoxCollision),
	               TEXT("AGoalZone [%s]: BoxCollision is null in BeginPlay."), *GetName()))
	{
		BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnBeginOverlap);
	}
}

void AGoalZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AGoalZone::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent,
                                AActor* OtherActor,
                                UPrimitiveComponent* OtherComp,
                                int32 OtherBodyIndex,
                                bool bFromSweep,
                                const FHitResult& SweepResult)
{
	if (!IsValid(OtherActor) || !OtherActor->ActorHasTag(TEXT("Player")))
	{
		return;
	}

	if (!ensureMsgf(IsValid(WinWidget),
	                TEXT("AGoalZone [%s]: WinWidget is null when player reached goal."),
	                *GetName()))
	{
		return;
	}

	UE_LOG(LogObstacleAssault, Log,
	       TEXT("AGoalZone [%s]: Player '%s' reached the goal."),
	       *GetName(), *OtherActor->GetName());

	WinWidget->OnGoalZoneReached();
}

void AGoalZone::CreateAndShowWinWidget()
{
	if (!ensureMsgf(WinWidgetClass,
	                TEXT("AGoalZone [%s]: WinWidgetClass is not set — assign it in the Blueprint defaults."),
	                *GetName()))
	{
		return;
	}

	// Guard against double-creation (BeginPlay should only fire once, but be safe).
	check(!IsValid(WinWidget));

	WinWidget = CreateWidget<UWinWidget>(GetWorld(), WinWidgetClass.Get());

	if (ensureMsgf(IsValid(WinWidget),
	               TEXT("AGoalZone [%s]: CreateWidget returned null."), *GetName()))
	{
		WinWidget->AddToViewport();
	}
}
