#include "Explosioning.h"
#include "Components/SphereComponent.h"
#include "Kismet/GameplayStatics.h"

AExplosioning::AExplosioning()
{
	ExplosionRadius = 400.0f;
	ExplosionDamage = 50.0f;
	PrimaryActorTick.bCanEverTick = false;

	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);

	ExplosionRange = CreateDefaultSubobject<USphereComponent>(TEXT("ExplosionRange"));
	ExplosionRange->SetupAttachment(Scene);
	ExplosionRange->InitSphereRadius(ExplosionRadius);
}

void AExplosioning::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(
		ExplosionTimerHandle,
		this,
		&AExplosioning::Explosion,
		1.5f,
		false
	);
}

void AExplosioning::Explosion()
{
	if (ExplosionParticle)
	{
		UGameplayStatics::SpawnEmitterAtLocation(
			GetWorld(),
			ExplosionParticle,
			GetActorLocation(),
			GetActorRotation(),
			FVector(4.0f, 4.0f, 4.0f),
			true
		);
	}

	if (ExplosionSound)
	{
		UGameplayStatics::PlaySoundAtLocation(
			GetWorld(),
			ExplosionSound,
			GetActorLocation()
		);
	}

	TArray<AActor*> OverlappingActors;
	ExplosionRange->GetOverlappingActors(OverlappingActors);

	for (AActor* Actor : OverlappingActors)
	{
		if (Actor && Actor->ActorHasTag("Player"))
		{
			UGameplayStatics::ApplyDamage(
				Actor, // 데미지를 입을 액터
				ExplosionDamage, // 입힐 데미지 양
				nullptr,
				this,
				UDamageType::StaticClass()
			);
		}
	}
	Destroy();
}
