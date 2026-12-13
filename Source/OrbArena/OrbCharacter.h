#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "OrbDamageable.h"
#include "OrbCharacter.generated.h"

UCLASS()
class ORBARENA_API AOrbCharacter : public ACharacter, public IOrbDamageable
{
	GENERATED_BODY()

public:
	AOrbCharacter();

	virtual void OnConstruction(const FTransform& Transform) override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float HealthPoints = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MaxHealth = 100.0f;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stats")
	bool IsDead = false;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Appearance")
	FLinearColor BodyColor = FLinearColor::White;

	UFUNCTION(BlueprintCallable, Category = "Stats")
	float UpdateHealthPoints(float Delta);

	UFUNCTION(BlueprintCallable, Category = "Stats")
	void UpdateIsDead();

	UFUNCTION(BlueprintNativeEvent, BlueprintCallable, Category = "Stats")
	void HandleDeath();
	virtual void HandleDeath_Implementation();

	UFUNCTION(BlueprintCallable, Category = "Appearance")
	void ChangeBodyColor();

	virtual void AffectHealth_Implementation(float Delta) override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION(BlueprintNativeEvent, Category = "Stats")
	void OnDamaged(float DamageTaken);
	virtual void OnDamaged_Implementation(float DamageTaken) {}
};
