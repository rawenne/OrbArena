#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbGun.generated.h"

class UStaticMeshComponent;
class UArrowComponent;
class AOrbProjectile;
class USoundBase;

UCLASS()
class ORBARENA_API AOrbGun : public AActor
{
	GENERATED_BODY()

public:
	AOrbGun();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* GunMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UArrowComponent* ProjectileSpawnPoint;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float ProjectilesPerSecond = 4.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	TSubclassOf<AOrbProjectile> ProjectileClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	TArray<USoundBase*> FireSounds;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void FireProjectile();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StartFiringProjectiles();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void StopFiringProjectiles();

private:
	FTimerHandle FireTimerHandle;
};
