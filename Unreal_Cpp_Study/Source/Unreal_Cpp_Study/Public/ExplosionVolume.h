#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ExplosionVolume.generated.h"

class UBoxComponent;
class AExplosioning;

UCLASS()
class UNREAL_CPP_STUDY_API AExplosionVolume : public AActor
{
	GENERATED_BODY()
	
public:	
	AExplosionVolume();
	UPROPERTY(VisibleAnywhere)
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere)
	UBoxComponent* ExplosionBox;
	UPROPERTY(EditDefaultsOnly)
	TSubclassOf<AExplosioning> Explosioning;
	UPROPERTY(EditAnywhere)
	int32 ExplosionNum;

	FVector RandomPointInVolume();
	UFUNCTION()
	void SpawnExplosioning();
};