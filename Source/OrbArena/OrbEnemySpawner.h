#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "OrbEnemySpawner.generated.h"

class UArrowComponent;

UCLASS()
class ORBARENA_API AOrbEnemySpawner : public AActor
{
	GENERATED_BODY()

public:
	AOrbEnemySpawner();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	UArrowComponent* SpawnArrow;
};
