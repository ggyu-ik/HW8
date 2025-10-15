#include "JinPlayerController.h"
#include "JinGameState.h"
#include "JinGameInstance.h"
#include "JinCharacter.h"
#include "EnhancedInputSubSystems.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Components/TextBlock.h"

AJinPlayerController::AJinPlayerController()
	: InputMappingContext(nullptr),
	Move(nullptr),
	Jump(nullptr),
	Look(nullptr),
	Sprint(nullptr),
	HUDWidgetClass(nullptr),
	HUDWidgetInstance(nullptr),
	MainMenuWidgetClass(nullptr),
	MainMenuWidgetInstance(nullptr),
	GameOverWidgetClass(nullptr),
	GameOverWidgetInstance(nullptr),
	GameClearMenuWidgetClass(nullptr),
	GameClearMenuWidgetInstance(nullptr)
{
}

UUserWidget* AJinPlayerController::GetHUDWidget() const
{
	return HUDWidgetInstance;
}

void AJinPlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (ULocalPlayer* LocalPlayer = GetLocalPlayer())
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			LocalPlayer->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			if (InputMappingContext)
			{
				Subsystem->AddMappingContext(InputMappingContext, 0);
			}
		}
	}

	FString CurrentMapName = GetWorld()->GetMapName();
	if (CurrentMapName.Contains("MenuLevel"))
	{
		ShowMainMenu();
	}
}

void AJinPlayerController::RemoveWidgetInstance()
{
	if (HUDWidgetInstance)
	{
		HUDWidgetInstance->RemoveFromParent();
		HUDWidgetInstance = nullptr;
	}

	if (MainMenuWidgetInstance)
	{
		MainMenuWidgetInstance->RemoveFromParent();
		MainMenuWidgetInstance = nullptr;
	}

	if (GameOverWidgetInstance)
	{
		GameOverWidgetInstance->RemoveFromParent();
		GameOverWidgetInstance = nullptr;
	}

	if (GameClearMenuWidgetInstance)
	{
		GameClearMenuWidgetInstance->RemoveFromParent();
		GameClearMenuWidgetInstance = nullptr;
	}
}

void AJinPlayerController::ShowMainMenu()
{
	RemoveWidgetInstance();

	if (MainMenuWidgetClass)
	{
		MainMenuWidgetInstance = CreateWidget<UUserWidget>(this, MainMenuWidgetClass);
		if (MainMenuWidgetInstance)
		{
			MainMenuWidgetInstance->AddToViewport();

			bShowMouseCursor = true;
			SetInputMode(FInputModeUIOnly());
		}

		UFunction* PlayFunAnimFunc = MainMenuWidgetInstance->FindFunction(FName("PlayFunAnim"));

		if (PlayFunAnimFunc)
		{
			MainMenuWidgetInstance->ProcessEvent(PlayFunAnimFunc, nullptr);
		}
		
		/*if (UTextBlock* ButtonText = Cast<UTextBlock>(MainMenuWidgetInstance->GetWidgetFromName(TEXT("StartButtonText"))))
		{
			if (bIsRestart)
			{
				ButtonText->SetText(FText::FromString(TEXT("Restart")));
			}
			else
			{
				ButtonText->SetText(FText::FromString(TEXT("start")));
			}
		}
		*/
	}
	SetPause(true);
}

void AJinPlayerController::ShowGameOverMenu()
{
	RemoveWidgetInstance();

	if (GameOverWidgetClass)
	{
		GameOverWidgetInstance = CreateWidget<UUserWidget>(this, GameOverWidgetClass);

		if (GameOverWidgetInstance)
		{
			GameOverWidgetInstance->AddToViewport();

			bShowMouseCursor = true;
			SetInputMode(FInputModeUIOnly());
		}

		if (UTextBlock* TotalScoreText = Cast<UTextBlock>(GameOverWidgetInstance->GetWidgetFromName(TEXT("TotalScoreText"))))
		{
			if(UJinGameInstance* JinGameInstance = Cast<UJinGameInstance>(UGameplayStatics::GetGameInstance(this)))
			{
				TotalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Total Score: %d"), JinGameInstance->TotalScore)));
			}
		}

		UFunction* PlayGameOverAnimFunc = GameOverWidgetInstance->FindFunction(FName("PlayGameOverAnim"));

		if (PlayGameOverAnimFunc)
		{
			GameOverWidgetInstance->ProcessEvent(PlayGameOverAnimFunc, nullptr);
		}
	}
	SetPause(true);
}

void AJinPlayerController::ShowGameClearMenu()
{
	RemoveWidgetInstance();

	if (GameClearMenuWidgetClass)
	{
		GameClearMenuWidgetInstance = CreateWidget<UUserWidget>(this, GameClearMenuWidgetClass);
		if (GameClearMenuWidgetInstance)
		{
			if (UTextBlock* TotalScoreText = Cast<UTextBlock>(GameClearMenuWidgetInstance->GetWidgetFromName(TEXT("TotalScore"))))
			{
				if (UJinGameInstance* JinGameInstance = Cast<UJinGameInstance>(UGameplayStatics::GetGameInstance(this)))
				{
					TotalScoreText->SetText(FText::FromString(FString::Printf(TEXT("Total Score: %d"), JinGameInstance->TotalScore)));
				}
			}
			GameClearMenuWidgetInstance->AddToViewport();

			bShowMouseCursor = true;
			SetInputMode(FInputModeUIOnly());
		}
	}
	SetPause(true);
}

void AJinPlayerController::ShowGameHUD()
{
	RemoveWidgetInstance();

	if (HUDWidgetClass)
	{
		HUDWidgetInstance = CreateWidget<UUserWidget>(this, HUDWidgetClass);
		if (HUDWidgetInstance)
		{
			HUDWidgetInstance->AddToViewport();

			bShowMouseCursor = false;
			SetInputMode(FInputModeGameOnly());
		}

		AJinGameState* JinGameState = GetWorld() ? GetWorld()->GetGameState<AJinGameState>() : nullptr;
		if (JinGameState)
		{
			JinGameState->UpdateHUD();
		}
	}
}

void AJinPlayerController::StartGame(int32 SetLevel)
{
	if (UJinGameInstance* JinGameInstance = Cast<UJinGameInstance>(UGameplayStatics::GetGameInstance(this)))
	{
		JinGameInstance->CurrentLevelIndex = SetLevel - 1;
		JinGameInstance->TotalScore = 0;

		if (AJinCharacter* JinCharacter = Cast<AJinCharacter>(this->GetPawn()))
		{
			JinGameInstance->HP = JinCharacter->GetMaxHealth();
		}
	}

	UGameplayStatics::OpenLevel(GetWorld(), FName("BasicLevel"));
	SetPause(false);
}
