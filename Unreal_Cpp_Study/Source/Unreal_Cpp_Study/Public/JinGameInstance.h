#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "JinGameInstance.generated.h"

UCLASS()
class UNREAL_CPP_STUDY_API UJinGameInstance : public UGameInstance
{
	GENERATED_BODY()
	
public:
	UJinGameInstance();
	
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 TotalScore;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "GameData")
	int32 CurrentLevelIndex;
	float HP;

	UFUNCTION(BlueprintCallable, Category = "GameData")
	void AddToScore(int32 Amount);
};