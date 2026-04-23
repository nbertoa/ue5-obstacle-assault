#include "KillZone.h"

#include "ObstacleAssault.h"
#include "Blueprint/UserWidget.h"
#include "Components/BoxComponent.h"

AKillZone::AKillZone()
{
	PrimaryActorTick.bCanEverTick = true;

	BoxCollision = CreateDefaultSubobject<UBoxComponent>(TEXT("BoxCollision"));
	SetRootComponent(BoxCollision);
}

void AKillZone::BeginPlay()
{
	Super::BeginPlay();

	CreateAndShowDeathWidget();

	if (ensureMsgf(IsValid(BoxCollision),
	               TEXT("AKillZone [%s]: BoxCollision is null in BeginPlay."), *GetName()))
	{
		BoxCollision->OnComponentBeginOverlap.AddDynamic(this, &ThisClass::OnBeginOverlap);
	}
}

void AKillZone::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AKillZone::OnBeginOverlap(UPrimitiveComponent* OverlappedComponent,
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

	if (!ensureMsgf(IsValid(DeathWidget),
	                TEXT("AKillZone [%s]: DeathWidget is null when player entered kill zone."),
	                *GetName()))
	{
		return;
	}

	UE_LOG(LogObstacleAssault, Log,
	       TEXT("AKillZone [%s]: Player '%s' entered kill zone."),
	       *GetName(), *OtherActor->GetName());

	DeathWidget->OnDeathZoneReached();
}

void AKillZone::CreateAndShowDeathWidget()
{
	if (!ensureMsgf(DeathWidgetClass,
	                TEXT("AKillZone [%s]: DeathWidgetClass is not set — assign it in the Blueprint defaults."),
	                *GetName()))
	{
		return;
	}

	check(!IsValid(DeathWidget));

	DeathWidget = CreateWidget<UDeathWidget>(GetWorld(), DeathWidgetClass.Get());

	if (ensureMsgf(IsValid(DeathWidget),
	               TEXT("AKillZone [%s]: CreateWidget returned null."), *GetName()))
	{
		DeathWidget->AddToViewport();
	}
}
