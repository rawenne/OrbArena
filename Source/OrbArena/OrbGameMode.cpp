#include "OrbGameMode.h"
#include "OrbEnemy.h"
#include "OrbEnemySpawner.h"
#include "OrbGameOverWidget.h"
#include "OrbHUDWidget.h"
#include "OrbPlayer.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AOrbGameMode::AOrbGameMode()
{
	DefaultPawnClass = AOrbPlayer::StaticClass();
	EnemyClass = AOrbEnemy::StaticClass();
	HUDWidgetClass = UOrbHUDWidget::StaticClass();
	GameOverWidgetClass = UOrbGameOverWidget::StaticClass();

	static ConstructorHelpers::FObjectFinder<USoundBase> BgMusic(TEXT("/Game/Ressources/Audio/A_InGame_BG_Music.A_InGame_BG_Music"));
	if (BgMusic.Succeeded())
	{
		BackgroundMusic = BgMusic.Object;
	}

	static ConstructorHelpers::FObjectFinder<USoundBase> RespawnSnd(TEXT("/Game/Ressources/Audio/A_Hero_Respawn_02.A_Hero_Respawn_02"));
	if (RespawnSnd.Succeeded())
	{
		RespawnSound = RespawnSnd.Object;
	}
}

void AOrbGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (BackgroundMusic)
	{
		UGameplayStatics::PlaySound2D(this, BackgroundMusic, 0.35f);
	}

	if (HUDWidgetClass)
	{
		APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0);
		ActiveHUD = CreateWidget<UOrbHUDWidget>(PC, HUDWidgetClass);
		if (ActiveHUD)
		{
			ActiveHUD->AddToViewport(0);
		}
	}

	GetWorldTimerManager().SetTimer(WaveDelayTimerHandle, this, &AOrbGameMode::StartWave, 1.0f, false);
}

void AOrbGameMode::SetSpawnTransform(const FTransform& NewTransform)
{
	PlayerSpawnTransform = NewTransform;
}

void AOrbGameMode::StartWave()
{
	if (!GetWorld())
	{
		return;
	}

	CurrentWave += 1;
	RemainingToSpawn = 3 + CurrentWave * 2;

	SpawnNextEnemy();
	if (RemainingToSpawn > 0)
	{
		GetWorldTimerManager().SetTimer(SpawnTimerHandle, this, &AOrbGameMode::SpawnNextEnemy, 0.7f, true);
	}
}

void AOrbGameMode::SpawnNextEnemy()
{
	if (RemainingToSpawn <= 0 || !EnemyClass || !GetWorld())
	{
		GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
		return;
	}

	TArray<AActor*> Spawners;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AOrbEnemySpawner::StaticClass(), Spawners);

	FTransform SpawnTransform = FTransform::Identity;
	if (Spawners.Num() > 0)
	{
		const int32 Idx = FMath::RandRange(0, Spawners.Num() - 1);
		SpawnTransform = Spawners[Idx]->GetActorTransform();
	}
	else
	{
		SpawnTransform.SetLocation(FVector(1000.0f, 0.0f, 100.0f));
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	if (AOrbEnemy* NewEnemy = GetWorld()->SpawnActor<AOrbEnemy>(EnemyClass, SpawnTransform, SpawnParams))
	{
		if (UCharacterMovementComponent* MoveComp = NewEnemy->GetCharacterMovement())
		{
			MoveComp->MaxWalkSpeed = 300.0f + CurrentWave * 25.0f;
		}
		EnemiesAlive += 1;
	}

	RemainingToSpawn -= 1;
	if (RemainingToSpawn <= 0)
	{
		GetWorldTimerManager().ClearTimer(SpawnTimerHandle);
	}
}

void AOrbGameMode::OnEnemyKilled()
{
	EnemiesAlive = FMath::Max(0, EnemiesAlive - 1);
	Score += 10;

	if (EnemiesAlive == 0 && RemainingToSpawn <= 0 && GetWorld())
	{
		GetWorldTimerManager().SetTimer(WaveDelayTimerHandle, this, &AOrbGameMode::StartWave, 3.0f, false);
	}
}

void AOrbGameMode::RespawnPlayer()
{
	Lives -= 1;
	if (Lives > 0 && GetWorld())
	{
		GetWorldTimerManager().SetTimer(RespawnTimerHandle, this, &AOrbGameMode::ExecuteRespawn, 2.0f, false);
	}
	else
	{
		ShowGameOver();
	}
}

void AOrbGameMode::ExecuteRespawn()
{
	if (!GetWorld() || !DefaultPawnClass)
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	APawn* NewPawn = GetWorld()->SpawnActor<APawn>(DefaultPawnClass, PlayerSpawnTransform, SpawnParams);
	if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
	{
		if (NewPawn)
		{
			PC->Possess(NewPawn);
		}
	}

	if (RespawnSound)
	{
		UGameplayStatics::PlaySound2D(this, RespawnSound, 0.8f);
	}
}

void AOrbGameMode::ShowGameOver()
{
	if (ActiveHUD)
	{
		ActiveHUD->RemoveFromParent();
		ActiveHUD = nullptr;
	}

	if (GameOverWidgetClass)
	{
		if (APlayerController* PC = UGameplayStatics::GetPlayerController(GetWorld(), 0))
		{
			if (UOrbGameOverWidget* GameOverUI = CreateWidget<UOrbGameOverWidget>(PC, GameOverWidgetClass))
			{
				GameOverUI->SetFinalStats(Score, CurrentWave);
				GameOverUI->AddToViewport(10);

				FInputModeUIOnly InputMode;
				InputMode.SetWidgetToFocus(GameOverUI->TakeWidget());
				PC->SetInputMode(InputMode);
				PC->SetShowMouseCursor(true);
			}
		}
	}
}
