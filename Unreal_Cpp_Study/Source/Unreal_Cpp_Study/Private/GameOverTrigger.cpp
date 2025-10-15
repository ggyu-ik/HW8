#include "GameOverTrigger.h"
#include "Components/BoxComponent.h"

AGameOverTrigger::AGameOverTrigger()
{
	Scene = CreateDefaultSubobject<USceneComponent>(TEXT("Scene"));
	SetRootComponent(Scene);

	StaticMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	StaticMesh->SetupAttachment(Scene);

	Box = CreateDefaultSubobject<UBoxComponent>(TEXT("GameOverBox"));
	Box->SetupAttachment(StaticMesh);
	PrimaryActorTick.bCanEverTick = false;
}