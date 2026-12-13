#include "OrbEnemySpawner.h"
#include "Components/ArrowComponent.h"

AOrbEnemySpawner::AOrbEnemySpawner()
{
	PrimaryActorTick.bCanEverTick = false;

	SpawnArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("SpawnArrow"));
	SpawnArrow->ArrowSize = 2.0f;
	SpawnArrow->ArrowColor = FColor::Red;
	RootComponent = SpawnArrow;
}
