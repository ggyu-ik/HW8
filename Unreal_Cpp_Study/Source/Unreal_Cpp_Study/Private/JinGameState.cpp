#include "JinGameState.h"
#include "JinGameInstance.h"
#include "JinPlayerController.h"
#include "JinCharacter.h"
#include "GameOverTrigger.h"
#include "Kismet/GameplayStatics.h"
#include "SpawnVolume.h"
#include "CoinItem.h"
#include "ExplosionVolume.h"
#include "Components/TextBlock.h"
#include "Blueprint/UserWidget.h"

AJinGameState::AJinGameState()
{
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	LevelDuration = 30.0f;
	CurrentLevelIndex = 0;
	MaxLevels = 3;
	RemainCoin = 0;
	ItemToSpawn = 0;
	bEndLevel = false;
	bIsTrigger = false;
}

void AJinGameState::BeginPlay()
{
	Super::BeginPlay();
	
	StartLevel();

	GetWorldTimerManager().SetTimer(
		HUDUpdateTimerHandle,
		this,
		&AJinGameState::UpdateHUD,
		0.1f,
		true
	);
}

int32 AJinGameState::GetScore() const
{
	return Score;
}

void AJinGameState::AddScore(int Amount)
{
	Score += Amount;
	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UJinGameInstance* JinGameInstance = Cast<UJinGameInstance>(GameInstance);
		if (JinGameInstance)
		{
			JinGameInstance->AddToScore(Amount);
		}
	}
}

void AJinGameState::StartLevel()
{
	bEndLevel = false;
	bIsTrigger = false;

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		if(UJinGameInstance* JinGameInstance = Cast<UJinGameInstance>(GameInstance))
		{
			CurrentLevelIndex = JinGameInstance->CurrentLevelIndex;
			UE_LOG(LogTemp, Warning, TEXT("Level: %d Start!"), CurrentLevelIndex + 1);

			switch (CurrentLevelIndex) // 레벨에 따라 스폰 위치 정하기
			{
			case 1:
				StartLocation = { -5200, 6310, 92 };
				UGameplayStatics::GetAllActorsOfClass(GetWorld(), AExplosionVolume::StaticClass(), FoundExplosionVolumes);
				if (AExplosionVolume* ExplosionVolume = Cast<AExplosionVolume>(FoundExplosionVolumes[0]))
				{
					GetWorldTimerManager().SetTimer(
						ExplosionTimerHandle,
						ExplosionVolume,
						&AExplosionVolume::SpawnExplosioning,
						3.0f,
						true
					);
				}
				break;

			case 2:
				StartLocation = { 3250, -10, 92 };
				GetWorld()->SpawnActor<AGameOverTrigger>(
					GameOverTriggerClass,
					FVector(4310, -2660, -400),
					FRotator::ZeroRotator
				);
				break;
			}

			if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
			{
				if (AJinPlayerController* JinPlayerController = Cast<AJinPlayerController>(PlayerController))
				{
					JinPlayerController->ShowGameHUD();
					if (AJinCharacter* JinCharacter = Cast<AJinCharacter>(JinPlayerController->GetPawn()))
					{
						JinCharacter->SetHealth(CurrentLevelIndex == 0 ? JinCharacter->GetMaxHealth() : JinGameInstance->HP);
						if (CurrentLevelIndex != 0) // 레벨 인덱스가 0이 아니면 캐릭터 순간이동 시키기
						{
							JinCharacter->SetActorLocation(StartLocation); 
						}
					}
				}
			}
		}
	}
	Score = 0;
	SpawnedCoinCount = 0;
	CollectedCoinCount = 0;
	
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASpawnVolume::StaticClass(), FoundSpawnVolumes);
	const FName LevelTag = *FString::Printf(TEXT("%d"), CurrentLevelIndex + 1);

	for (auto& SpawnVolume : FoundSpawnVolumes)
	{
		if (SpawnVolume && SpawnVolume->ActorHasTag(LevelTag))
		{
			if(ASpawnVolume* Volume = Cast<ASpawnVolume>(SpawnVolume))
			{
				LevelVolumes.Add(Volume);
			}
		}
	}

	int32 size = LevelVolumes.Num();

	if (size > 0)
	{
		ItemToSpawn = FMath::DivideAndRoundUp(40 + (CurrentLevelIndex * 20), size) * size; // 레벨당 아이템 총 개수
		SpawnedActors.Reserve(ItemToSpawn); // 미리 배열 크기 할당해놓기(재할당 안일어나게)

		for(int32 Volume = 0; Volume < size; ++Volume)
		{
			ASpawnVolume* SpawnVolume = Cast<ASpawnVolume>(LevelVolumes[Volume]);

			if (SpawnVolume)
			{
				for (int32 i = 0; i < ItemToSpawn / size; ++i) // 스폰볼륨마다 동일한 개수의 아이템 스폰
				{
					AActor* SpawnedActor = SpawnVolume->SpawnRandomItem();
					if (SpawnedActor)
					{
						SpawnedActors.Add(SpawnedActor); // 소환된 아이템 담기
						if (SpawnedActor->IsA(ACoinItem::StaticClass()))
						{
							++SpawnedCoinCount;
						}
					}
				}
			}
		}
	}

	RemainCoin = SpawnedCoinCount;

	GetWorldTimerManager().SetTimer(
		LevelTimerHandle,
		this,
		&AJinGameState::OnGameOver,
		LevelDuration * (CurrentLevelIndex + 1),
		false
	);
}

void AJinGameState::OnLevelTimeUp()
{
	EndLevel();
}

void AJinGameState::OnCoinCollected()
{
	++CollectedCoinCount;
	
	RemainCoin = SpawnedCoinCount - CollectedCoinCount;
	/*if (SpawnedCoinCount > 0 && CollectedCoinCount >= SpawnedCoinCount)
	{
		EndLevel();
	}*/
}

void AJinGameState::EndLevel()
{
	bEndLevel = true; // 레벨 끝남
	bIsTrigger = true;
	GetWorldTimerManager().ClearTimer(WaveTimerHandle);
	GetWorldTimerManager().ClearTimer(LevelTimerHandle);
	GetWorldTimerManager().ClearTimer(ExplosionTimerHandle);

	if (UGameInstance* GameInstance = GetGameInstance())
	{
		UJinGameInstance* JinGameInstance = Cast<UJinGameInstance>(GameInstance);
		if (JinGameInstance)
		{
			++CurrentLevelIndex;
			JinGameInstance->CurrentLevelIndex = CurrentLevelIndex;
		}
		
		if(APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
		{
			if (AJinCharacter* JinCharacter = Cast<AJinCharacter>(PlayerController->GetPawn()))
			{
				JinGameInstance->HP = JinCharacter->GetHealth();
			}

			if (CurrentLevelIndex >= MaxLevels)
			{
				if (JinGameInstance && JinGameInstance->TotalScore < 500)
				{
					OnGameOver();
					return;
				}
				else if (JinGameInstance && JinGameInstance->TotalScore >= 500)
				{
					if (AJinPlayerController* JinPlayerController = Cast<AJinPlayerController>(PlayerController))
					{
						JinPlayerController->ShowGameClearMenu();
						return;
					}
				}
			}
			else
			{
				for (auto& Item : SpawnedActors)
				{
					if (Item && !Item->IsPendingKillPending()) // 이 Item이 Destroy()가 호출돼서 곧 사라질 상태인지 확인하는 함수
					{
						Item->Destroy();
					}
				}
				for (auto& SpawnVolume : LevelVolumes)
				{
					if (SpawnVolume)
					{
						SpawnVolume->Destroy();
					}
				}
				SpawnedActors.Empty(); // 스폰된 아이템 배열 초기화
				LevelVolumes.Empty(); // 레벨 볼륨 초기화

				GetWorldTimerManager().SetTimer(
					WaveTimerHandle,
					this,
					&AJinGameState::StartLevel,
					3.0f,
					false
				);
			}
		}

		
	}

	

	/*if (LevelMapNames.IsValidIndex(CurrentLevelIndex))
	{
		UGameplayStatics::OpenLevel(GetWorld(), LevelMapNames[CurrentLevelIndex]);
	}
	else
	{
		OnGameOver();
	}*/
}

void AJinGameState::OnGameOver()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AJinPlayerController* JinPlayerController = Cast<AJinPlayerController>(PlayerController))
		{
			JinPlayerController->ShowGameOverMenu();
		}
	}
}

void AJinGameState::UpdateHUD()
{
	if (APlayerController* PlayerController = GetWorld()->GetFirstPlayerController())
	{
		if (AJinPlayerController* JinPlayerController = Cast<AJinPlayerController>(PlayerController))
		{
			if (UUserWidget* HUDWidget = JinPlayerController->GetHUDWidget())
			{
				if (UTextBlock* TimeText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Time"))))
				{
					if(!bEndLevel)
					{
						float RemainingLevelTime = GetWorldTimerManager().GetTimerRemaining(LevelTimerHandle);
						TimeText->SetText(FText::FromString(FString::Printf(TEXT("Time: %.1f"), RemainingLevelTime)));
					}
					else
					{
						TimeText->SetText(FText::FromString(TEXT("Time: 0.0")));
					}
				}

				if (UTextBlock* TotalScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("TotalScore"))))
				{
					if (UGameInstance* GameInstance = GetGameInstance())
					{
						UJinGameInstance* JinGameInstance = Cast<UJinGameInstance>(GameInstance);
						if (JinGameInstance)
						{
							TotalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Total Score: %d"), JinGameInstance->TotalScore)));
						}
					}
				}

				if (UTextBlock* ScoreText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Score"))))
				{
					ScoreText->SetText(FText::FromString(FString::Printf(TEXT("Score: %d"), Score)));
				}

				if (UTextBlock* LevelIndexText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Level"))))
				{
					if(!bEndLevel) // 레벨이 안끝났으면 (=활성화중이면)
					{
						LevelIndexText->SetText(FText::FromString(FString::Printf(TEXT("Level %d"), CurrentLevelIndex + 1)));
					}
					else
					{
						float RemainingWave = GetWorldTimerManager().GetTimerRemaining(WaveTimerHandle);
						LevelIndexText->SetText(FText::FromString(FString::Printf(TEXT("Next Level Wait.. %.1fs"), RemainingWave)));
					}
				}

				if (UTextBlock* RemainCoinText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Coin"))))
				{
					RemainCoinText->SetText(FText::FromString(FString::Printf(TEXT("Remain Coin: %d"), RemainCoin)));
				}

				if (AJinCharacter* JinCharacter = Cast<AJinCharacter>(JinPlayerController->GetPawn()))
				{
					if (UTextBlock* HPText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("HP"))))
					{
						HPText->SetText(FText::FromString(FString::Printf(TEXT("HP : %.f / %.f"), JinCharacter->GetHealth(), JinCharacter->GetMaxHealth())));
					}

					/*if (UTextBlock* SlowText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Slow"))))
					{
						if(JinCharacter->bIsSlowing)
						{
							float RemainingSlowTime = GetWorldTimerManager().GetTimerRemaining(JinCharacter->SlowingTimerHandle);
							SlowText->SetVisibility(ESlateVisibility::Visible);
							SlowText->SetText(FText::FromString(FString::Printf(TEXT("Slow: %.1f"), RemainingSlowTime)));
						}
						else
						{
							SlowText->SetVisibility(ESlateVisibility::Hidden);
						}
					}

					if (UTextBlock* ReverseText = Cast<UTextBlock>(HUDWidget->GetWidgetFromName(TEXT("Reverse"))))
					{
						if (JinCharacter->bIsReverseControl)
						{
							float RemainingReverseTime = GetWorldTimerManager().GetTimerRemaining(JinCharacter->ReverseControlTimerHandle);
							ReverseText->SetVisibility(ESlateVisibility::Visible);
							ReverseText->SetText(FText::FromString(FString::Printf(TEXT("Reverse: %.1f"), RemainingReverseTime)));
						}
						else
						{
							ReverseText->SetVisibility(ESlateVisibility::Hidden);
						}
					}*/
				}
			}
		}
	}
}