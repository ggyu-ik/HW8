#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RotationCircle.generated.h"

UCLASS()
class UNREAL_CPP_STUDY_API ARotationCircle : public AActor
{
	GENERATED_BODY()
	
public:	
	ARotationCircle();

	UPROPERTY(EditAnywhere, Category = "Rotator")
	float RotatorSpeed;
	UPROPERTY(VisibleAnywhere, Category = "Rotator")
	int32 RotatorDirection;
	UPROPERTY(VisibleAnywhere)
	USceneComponent* Scene;
	UPROPERTY(EditDefaultsOnly)
	UStaticMeshComponent* StaticMesh;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
};