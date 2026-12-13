#pragma once

#include "CoreMinimal.h"
#include "AIController.h"
#include "OrbEnemyController.generated.h"

UCLASS()
class ORBARENA_API AOrbEnemyController : public AAIController
{
	GENERATED_BODY()

public:
	AOrbEnemyController();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ChaseUpdateInterval = 0.5f;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float AcceptanceRadius = 50.0f;

protected:
	virtual void OnPossess(APawn* InPawn) override;
	virtual void OnUnPossess() override;

	UFUNCTION(BlueprintCallable, Category = "AI")
	void ChasePlayer();

private:
	FTimerHandle ChaseTimerHandle;
};
