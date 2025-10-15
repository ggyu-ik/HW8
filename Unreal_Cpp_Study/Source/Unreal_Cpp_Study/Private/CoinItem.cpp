#include "CoinItem.h"
#include "Engine/World.h"
#include "JinGameState.h"

ACoinItem::ACoinItem()
{
	PointValue = 0;
	ItemType = "DefaultCoin";
	PrimaryActorTick.bCanEverTick = true;
	RotatorSpeed = 0.0f;
	Distance = 50.0f;
	Speed = 50.0f;
	Direction = 1;
}

void ACoinItem::BeginPlay()
{
	Super::BeginPlay();

	StartLocation = GetActorLocation();
	CurrentLocation = StartLocation;
}

void ACoinItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AddActorLocalRotation(FRotator(0, RotatorSpeed * DeltaTime, 0));

	CurrentLocation.Z = CurrentLocation.Z + Speed * Direction * DeltaTime;

	if (CurrentLocation.Z > StartLocation.Z + Distance)
	{
		CurrentLocation.Z = StartLocation.Z + Distance;
		Direction = -1;
	}
	else if(CurrentLocation.Z < StartLocation.Z)
	{
		CurrentLocation.Z = StartLocation.Z;
		Direction = 1;
	}
	SetActorLocation(FVector(StartLocation.X, StartLocation.Y, CurrentLocation.Z));
}

void ACoinItem::ActivateItem(AActor* Activator)
{
	Super::ActivateItem(Activator);

	if (Activator && Activator->ActorHasTag("Player"))
	{
		if (UWorld* World = GetWorld())
		{
			if (AJinGameState* GameState = World->GetGameState<AJinGameState>())
			{
				GameState->AddScore(PointValue);
				GameState->OnCoinCollected();
			}
		}
		DestroyItem();
	}
}