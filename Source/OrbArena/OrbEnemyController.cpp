#include "OrbEnemyController.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AOrbEnemyController::AOrbEnemyController()
{
	PrimaryActorTick.bCanEverTick = false;
}

void AOrbEnemyController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	if (GetWorld())
	{
		ChasePlayer();
		GetWorldTimerManager().SetTimer(ChaseTimerHandle, this, &AOrbEnemyController::ChasePlayer, ChaseUpdateInterval, true);
	}
}

void AOrbEnemyController::OnUnPossess()
{
	if (GetWorld())
	{
		GetWorldTimerManager().ClearTimer(ChaseTimerHandle);
	}
	Super::OnUnPossess();
}

void AOrbEnemyController::ChasePlayer()
{
	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
	if (IsValid(PlayerPawn) && IsValid(GetPawn()))
	{
		MoveToActor(PlayerPawn, AcceptanceRadius);
	}
}
