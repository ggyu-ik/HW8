#include "JinCharacter.h"
#include "JinPlayerController.h"
#include "JinGameState.h"
#include "SlowItem.h"
#include "EnhancedInputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/WidgetComponent.h"
#include "Components/TextBlock.h"

AJinCharacter::AJinCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	SpringArmComp = CreateDefaultSubobject<USpringArmComponent>(TEXT("SpringArm"));
	SpringArmComp->SetupAttachment(RootComponent);
	SpringArmComp->TargetArmLength = 300.0f; // 스프링 암 길이
	SpringArmComp->bUsePawnControlRotation = true; // 카메라 시점 자유롭게 하기

	CameraComp = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	CameraComp->SetupAttachment(SpringArmComp, USpringArmComponent::SocketName); // 스프링 암의 끝부분에 카메라를 붙인다.
	CameraComp->bUsePawnControlRotation = false; // 카메라는 꺼야 자연스러움

	DebuffTimerWidget = CreateDefaultSubobject<UWidgetComponent>(TEXT("DebuffTimerWidget"));
	DebuffTimerWidget->SetupAttachment(GetMesh());
	DebuffTimerWidget->SetWidgetSpace(EWidgetSpace::Screen);

	NormalSpeed = 600.0f;
	SprintSpeedMultiplier = 1.5f;
	SprintSpeed = NormalSpeed * SprintSpeedMultiplier;

	GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;

	MaxHealth = 100.0f;
	Health = MaxHealth;
	bIsSlowing = false;
	bIsReverseControl = false;
}

void AJinCharacter::BeginPlay()
{
	Super::BeginPlay();
}

float AJinCharacter::GetHealth() const
{
	return Health;
}

float AJinCharacter::GetMaxHealth() const
{
	return MaxHealth;
}

void AJinCharacter::AddHealth(float Amount)
{
	Health = FMath::Clamp(Health + Amount, 0.0f, MaxHealth);
}

void AJinCharacter::SetHealth(float HP)
{
	Health = HP;
}

void AJinCharacter::SetbIsSlowingFalse()
{
	bIsSlowing = false;
}

void AJinCharacter::SetbIsReverseControlFalse()
{
	bIsReverseControl = false;
}

void AJinCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (AJinPlayerController* PlayerController = Cast<AJinPlayerController>(GetController()))
		{
			if (PlayerController->Move)
			{
				EnhancedInput->BindAction(PlayerController->Move, ETriggerEvent::Triggered, this, &AJinCharacter::Move);
			}

			if (PlayerController->Jump)
			{
				EnhancedInput->BindAction(PlayerController->Jump, ETriggerEvent::Triggered, this, &AJinCharacter::StartJump);
				EnhancedInput->BindAction(PlayerController->Jump, ETriggerEvent::Completed, this, &AJinCharacter::StopJump);
			}

			if (PlayerController->Look)
			{
				EnhancedInput->BindAction(PlayerController->Look, ETriggerEvent::Triggered, this, &AJinCharacter::Look);
			}

			if (PlayerController->Sprint)
			{
				EnhancedInput->BindAction(PlayerController->Sprint, ETriggerEvent::Triggered, this, &AJinCharacter::StartSprint);
				EnhancedInput->BindAction(PlayerController->Sprint, ETriggerEvent::Completed, this, &AJinCharacter::StopSprint);
			}
		}
	}
}

float AJinCharacter::TakeDamage(
	float DamageAmount,
	FDamageEvent const& DamageEvent,
	AController* EventInstigator,
	AActor* DamageCauser)
{
	float ActualDamage = Super::TakeDamage(DamageAmount, DamageEvent, EventInstigator, DamageCauser);

	Health = FMath::Clamp(Health - DamageAmount, 0.0f, MaxHealth);

	if (Health <= 0.0f)
	{
		OnDeath();
	}

	return ActualDamage;
}

void AJinCharacter::Move(const FInputActionValue& value)
{
	if (!Controller) return;

	const FVector2D MoveInput = value.Get<FVector2D>();

	if (bIsSlowing)
	{
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed * 0.5;
	}
	else
	{
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	}

	if (!FMath::IsNearlyZero(MoveInput.X))
	{
		if(bIsReverseControl)
		{
			AddMovementInput(GetActorForwardVector(), MoveInput.X * -1);
		}
		else
		{
			AddMovementInput(GetActorForwardVector(), MoveInput.X);
		}
	}

	if (!FMath::IsNearlyZero(MoveInput.Y))
	{
		if (bIsReverseControl)
		{
			AddMovementInput(GetActorRightVector(), MoveInput.Y * -1);
		}
		else
		{
			AddMovementInput(GetActorRightVector(), MoveInput.Y);
		}
	}
}

void AJinCharacter::StartJump(const FInputActionValue& value)
{
	if (value.Get<bool>())
	{
		Jump();
	}
}

void AJinCharacter::StopJump(const FInputActionValue& value)
{
	if (value.Get<bool>())
	{
		StopJumping();
	}
}

void AJinCharacter::Look(const FInputActionValue& value)
{
	FVector2D LookInput = value.Get<FVector2D>();
	AddControllerYawInput(LookInput.X);
	AddControllerPitchInput(LookInput.Y);
}

void AJinCharacter::StartSprint(const FInputActionValue& value)
{
	if (GetCharacterMovement() && !bIsSlowing)
	{
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
	else if (GetCharacterMovement() && bIsSlowing)
	{
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed * 0.5;
	}
}

void AJinCharacter::StopSprint(const FInputActionValue& value)
{
	if (GetCharacterMovement() && !bIsSlowing)
	{
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed;
	}
	else if (GetCharacterMovement() && bIsSlowing)
	{
		GetCharacterMovement()->MaxWalkSpeed = NormalSpeed * 0.5;
	}
}

void AJinCharacter::OnDeath()
{
	AJinGameState* JinGameState = GetWorld() ? GetWorld()->GetGameState<AJinGameState>() : nullptr;
	if (JinGameState)
	{
		JinGameState->OnGameOver();
	}
}

void AJinCharacter::UpdateDebuffTimer()
{
	if (!DebuffTimerWidget) return;

	UUserWidget* DebuffTimerWidgetInstance = DebuffTimerWidget->GetUserWidgetObject();
	if (!DebuffTimerWidgetInstance) return;

	if (UTextBlock* SlowText = Cast<UTextBlock>(DebuffTimerWidgetInstance->GetWidgetFromName(TEXT("Slow"))))
	{
		if (bIsSlowing)
		{
			float RemainingSlowingTimer = GetWorldTimerManager().GetTimerRemaining(SlowingTimerHandle);
			SlowText->SetVisibility(ESlateVisibility::Visible);
			SlowText->SetText(FText::FromString(FString::Printf(TEXT("Slow : %.1f"), RemainingSlowingTimer)));
		}
		else
		{
			SlowText->SetVisibility(ESlateVisibility::Hidden);
		}
	}

	if (UTextBlock* ReverseText = Cast<UTextBlock>(DebuffTimerWidgetInstance->GetWidgetFromName(TEXT("Reverse"))))
	{
		if (bIsReverseControl)
		{
			float RemainingReverseTimer = GetWorldTimerManager().GetTimerRemaining(ReverseControlTimerHandle);
			ReverseText->SetVisibility(ESlateVisibility::Visible);
			ReverseText->SetText(FText::FromString(FString::Printf(TEXT("Reverse : %.1f"), RemainingReverseTimer)));
		}
		else
		{
			ReverseText->SetVisibility(ESlateVisibility::Hidden);
		}
	}
}

void AJinCharacter::ActivateSlowItem()
{
	bIsSlowing = true;
	GetWorld()->GetTimerManager().SetTimer(
		SlowingTimerHandle,
		this,
		&AJinCharacter::SetbIsSlowingFalse,
		2.0f,
		false
	);
	GetWorld()->GetTimerManager().SetTimer(
		UpdateSlowTimerHandle,
		this,
		&AJinCharacter::UpdateDebuffTimer,
		0.1f,
		true
	);
}

void AJinCharacter::ActivateReverseControlItem()
{
	bIsReverseControl = true;
	GetWorld()->GetTimerManager().SetTimer(
		ReverseControlTimerHandle,
		this,
		&AJinCharacter::SetbIsReverseControlFalse,
		2.0f,
		false
	);
	GetWorld()->GetTimerManager().SetTimer(
		UpdateReverseTimerHandle,
		this,
		&AJinCharacter::UpdateDebuffTimer,
		0.1f,
		true
	);
}
