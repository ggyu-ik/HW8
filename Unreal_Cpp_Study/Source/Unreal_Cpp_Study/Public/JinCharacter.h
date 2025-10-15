#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "JinCharacter.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UWidgetComponent;
struct FInputActionValue;

UCLASS()
class UNREAL_CPP_STUDY_API AJinCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AJinCharacter();

	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SpringArmComp;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* CameraComp;
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	UWidgetComponent* DebuffTimerWidget;

	UFUNCTION(BlueprintPure, Category = "Health")
	float GetHealth() const;
	UFUNCTION(BlueprintPure, Category = "Health")
	float GetMaxHealth() const;
	UFUNCTION(BlueprintCallable, Category = "Health")
	void AddHealth(float Amount);

	bool bIsSlowing;
	bool bIsReverseControl;
	FTimerHandle SlowingTimerHandle;
	FTimerHandle UpdateSlowTimerHandle;
	FTimerHandle ReverseControlTimerHandle;
	FTimerHandle UpdateReverseTimerHandle;

	void SetHealth(float HP);
	void ActivateSlowItem();
	void ActivateReverseControlItem();

protected:
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float Health;


	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual float TakeDamage(
		float DamageAmount, // 입은 데미지 양
		struct FDamageEvent const& DamageEvent, // 어떤 유형으로 데미지를 입혔는지(여기선 필요없음)
		AController* EventInstigator, // 데미지를 발생시킨 주체(여기선 필요없음)
		AActor* DamageCauser) override; // 데미지를 일으킨 오브젝트(지뢰)

	UFUNCTION()
	void Move(const FInputActionValue& value);
	UFUNCTION()
	void StartJump(const FInputActionValue& value);
	UFUNCTION()
	void StopJump(const FInputActionValue& value);
	UFUNCTION()
	void Look(const FInputActionValue& value);
	UFUNCTION()
	void StartSprint(const FInputActionValue& value);
	UFUNCTION()
	void StopSprint(const FInputActionValue& value);
	UFUNCTION()
	void SetbIsSlowingFalse();
	void SetbIsReverseControlFalse();

	void OnDeath();
	void UpdateDebuffTimer();

private:
	float NormalSpeed;
	float SprintSpeedMultiplier;
	float SprintSpeed;
};