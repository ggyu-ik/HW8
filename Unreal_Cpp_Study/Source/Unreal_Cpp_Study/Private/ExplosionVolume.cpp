#include "ExplosionVolume.h"
#include "Explosioning.h"
#include "Components/BoxComponent.h"

AExplosionVolume::AExplosionVolume()
{
	PrimaryActorTick.bCanEverTick = false;

	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);

	ExplosionBox = CreateDefaultSubobject<UBoxComponent>(TEXT("ExplosionBox"));
	ExplosionBox->SetupAttachment(Scene);

	ExplosionNum = 3;
}

FVector AExplosionVolume::RandomPointInVolume()
{
	const FVector BoxExtent = ExplosionBox->GetScaledBoxExtent();
	const FTransform BoxTransform = ExplosionBox->GetComponentTransform();

	FVector Local = FVector(FMath::FRandRange(-BoxExtent.X, BoxExtent.X), FMath::FRandRange(-BoxExtent.Y, BoxExtent.Y), FMath::FRandRange(-BoxExtent.Z, BoxExtent.Z));

	return BoxTransform.TransformPositionNoScale(Local);
}

void AExplosionVolume::SpawnExplosioning()
{
	for(int i = 0; i < ExplosionNum; ++i)
	{
		GetWorld()->SpawnActor<AActor>(
			Explosioning,
			RandomPointInVolume(),
			ExplosionBox->GetComponentRotation()
		);
	}
}