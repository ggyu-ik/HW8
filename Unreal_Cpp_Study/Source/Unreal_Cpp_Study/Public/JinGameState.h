#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameState.h"
#include "JinGameState.generated.h"

class UBotton;
class UTextBlock;
class ASpawnVolume;
class AGameOverTrigger;
class AExplosionVolume;

UCLASS()
class UNREAL_CPP_STUDY_API AJinGameState : public AGameState
{
	GENERATED_BODY()

public:
	AJinGameState();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Score")
	int32 Score;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Coin")
	int32 SpawnedCoinCount;
	UPROPERTY(VisibleAnywhere,BlueprintReadWrite, Category = "Coin")
	int32 CollectedCoinCount;
	
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	float LevelDuration;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Level")
	int32 CurrentLevelIndex;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Level")
	int32 MaxLevels;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	TArray<FName> LevelMapNames;
	UPROPERTY(VisibleAnywhere, BlueprintReadWrite, Category = "Level")
	FVector StartLocation;
	UPROPERTY(BlueprintReadOnly, Category = "Level")
	bool bIsTrigger;
	UPROPERTY(EditAnywhere)
	TSubclassOf<AGameOverTrigger> GameOverTriggerClass;
	
	int32 ItemToSpawn;
	int32 RemainCoin;	

	FTimerHandle LevelTimerHandle;
	FTimerHandle HUDUpdateTimerHandle;
	FTimerHandle WaveTimerHandle;
	FTimerHandle ExplosionTimerHandle;

	TArray<AActor*> SpawnedActors; // 스폰된 아이템을 담을 배열
	TArray<AActor*> FoundSpawnVolumes; // 맵에 배치된 모든 스폰볼륨을 담을 배열
	TArray<ASpawnVolume*> LevelVolumes; // 레벨에 맞는 스폰볼륨을 담을 배열
	TArray<AActor*> FoundExplosionVolumes;
	bool bEndLevel;
	

	UFUNCTION(BlueprintPure, Category = "Score")
	int32 GetScore() const;
	UFUNCTION(BlueprintCallable, Category = "Score")
	void AddScore(int Amount);
	UFUNCTION(BlueprintCallable, Category = "Level")
	void OnGameOver();
	UFUNCTION(BlueprintCallable, Category = "Level")
	void EndLevel();

	void StartLevel();
	void OnLevelTimeUp();

	void OnCoinCollected();
	

	void UpdateHUD();
};
