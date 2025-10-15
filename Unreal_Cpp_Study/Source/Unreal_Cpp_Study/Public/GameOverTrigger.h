#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameOverTrigger.generated.h"

class UBoxComponent;
UCLASS()
class UNREAL_CPP_STUDY_API AGameOverTrigger : public AActor
{
	GENERATED_BODY()
	
public:	
	AGameOverTrigger();

	UPROPERTY(VisibleAnywhere)
	USceneComponent* Scene;
	UPROPERTY(EditDefaultsOnly)
	UStaticMeshComponent* StaticMesh;
	UPROPERTY(EditDefaultsOnly)
	UBoxComponent* Box;
};
