#pragma once

#include "CoreMinimal.h"
#include "OrbCharacter.h"
#include "InputActionValue.h"
#include "OrbPlayer.generated.h"

class USpringArmComponent;
class UCameraComponent;
class UChildActorComponent;
class UInputMappingContext;
class UInputAction;
class AOrbGun;
class USoundBase;

UCLASS()
class ORBARENA_API AOrbPlayer : public AOrbCharacter
{
	GENERATED_BODY()

public:
	AOrbPlayer();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	USpringArmComponent* SelfieStick;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	UCameraComponent* Camera;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Weapon")
	UChildActorComponent* Gun;

	UPROPERTY(BlueprintReadOnly, Category = "Weapon")
	AOrbGun* GunRef = nullptr;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* IA_Move;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* IA_MouseMove;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* IA_FireProjectile;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Input")
	UInputAction* IA_AutoFire;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	TArray<USoundBase*> HitSounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* DeathSound;

	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void HandleDeath_Implementation() override;

	UFUNCTION(BlueprintCallable, Category = "Input")
	static void ConfigureTopDownMappingContext(UInputMappingContext* IMC, UInputAction* MoveAction, UInputAction* AutoFireAction, UInputAction* FireAction, UInputAction* MouseMoveAction);

protected:
	virtual void BeginPlay() override;
	virtual void OnDamaged_Implementation(float DamageTaken) override;

	void Move(const FInputActionValue& Value);
	void MouseMove(const FInputActionValue& Value);
	void StartFiring(const FInputActionValue& Value);
	void StopFiring(const FInputActionValue& Value);
	void AutoFireTriggered(const FInputActionValue& Value);
	void AutoFireCompleted(const FInputActionValue& Value);

private:
	void EnsureInputAssetsLoaded();
};
