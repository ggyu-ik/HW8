#pragma once

#include "CoreMinimal.h"
#include "BaseItem.h"
#include "CoinItem.generated.h"

UCLASS()
class UNREAL_CPP_STUDY_API ACoinItem : public ABaseItem
{
	GENERATED_BODY()
	
public:
	ACoinItem();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 PointValue;
	UPROPERTY(EditDefaultsOnly, Category = "Item")
	float RotatorSpeed;
	UPROPERTY(EditDefaultsOnly, Category = "Item")
	float Distance;
	UPROPERTY(EditDefaultsOnly, Category = "Item")
	float Speed;
	int32 Direction;

	FVector StartLocation;
	FVector CurrentLocation;

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void ActivateItem(AActor* Activator) override;
};