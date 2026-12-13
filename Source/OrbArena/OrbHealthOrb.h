#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbHealthOrb.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class URotatingMovementComponent;
class USoundBase;

UCLASS()
class ORBARENA_API AOrbHealthOrb : public AActor
{
	GENERATED_BODY()

public:
	AOrbHealthOrb();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	USphereComponent* OrbCollision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UStaticMeshComponent* OrbMesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	URotatingMovementComponent* RotatingMovement;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Pickup")
	float HealAmount = 25.0f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* PickupSound;

protected:
	UFUNCTION()
	void OnOrbOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);
};
