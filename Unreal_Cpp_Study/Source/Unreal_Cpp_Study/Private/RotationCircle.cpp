#include "RotationCircle.h"

ARotationCircle::ARotationCircle()
{
	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);
	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(Scene);

	PrimaryActorTick.bCanEverTick = true;
	RotatorSpeed = 0.0f;
	RotatorDirection = 0;
}

void ARotationCircle::BeginPlay()
{
	Super::BeginPlay();
	RotatorSpeed = FMath::RandRange(90.0f, 120.0f);
	RotatorDirection = FMath::RandRange(0, 1);
	if (RotatorDirection == 0)
	{
		RotatorDirection = -1;
	}
	else
	{
		RotatorDirection = 1;
	}
}

void ARotationCircle::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	AddActorLocalRotation({ 0, RotatorSpeed * RotatorDirection * DeltaTime, 0 });
}