#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Explosioning.generated.h"

class USphereComponent;
UCLASS()
class UNREAL_CPP_STUDY_API AExplosioning : public AActor
{
	GENERATED_BODY()
	
public:
	AExplosioning();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere)
	USceneComponent* Scene;
	UPROPERTY(VisibleAnywhere)
	USphereComponent* ExplosionRange;
	UPROPERTY(EditAnywhere, Category = "Explosion")
	float ExplosionRadius;
	UPROPERTY(EditAnywhere, Category = "Explosion")
	int32 ExplosionDamage;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
	UParticleSystem* ExplosionParticle;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Effects")
	USoundBase* ExplosionSound;

	FTimerHandle ExplosionTimerHandle;

	void Explosion();
};
