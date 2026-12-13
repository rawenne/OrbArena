#pragma once

#include "CoreMinimal.h"
#include "OrbCharacter.h"
#include "OrbEnemy.generated.h"

class UBoxComponent;
class AOrbHealthOrb;
class UParticleSystem;
class USoundBase;

UCLASS()
class ORBARENA_API AOrbEnemy : public AOrbCharacter
{
	GENERATED_BODY()

public:
	AOrbEnemy();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UBoxComponent* PlayerDamagingBox;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float DamageAmount = 5.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float DamageInterval = 0.33f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drops")
	float HealthOrbDropChance = 0.3f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Drops")
	TSubclassOf<AOrbHealthOrb> HealthOrbClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "VFX")
	UParticleSystem* DeathExplosionEffect;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	TArray<USoundBase*> SpawnSounds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	TArray<USoundBase*> DeathSounds;

	virtual void HandleDeath_Implementation() override;

protected:
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnDamageBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnDamageBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION()
	void DamagePlayer();

private:
	UPROPERTY()
	AActor* OverlappingPlayer = nullptr;

	FTimerHandle DamageTimerHandle;
};
