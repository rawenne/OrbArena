#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "OrbGameMode.generated.h"

class AOrbEnemy;
class AOrbPlayer;
class UOrbHUDWidget;
class UOrbGameOverWidget;
class USoundBase;

UCLASS()
class ORBARENA_API AOrbGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AOrbGameMode();

	UPROPERTY(BlueprintReadWrite, Category = "Game")
	FTransform PlayerSpawnTransform;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	int32 Lives = 3;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	int32 Score = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	int32 CurrentWave = 0;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	int32 EnemiesAlive = 0;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spawning")
	TSubclassOf<AOrbEnemy> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UOrbHUDWidget> HUDWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UOrbGameOverWidget> GameOverWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* BackgroundMusic;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Audio")
	USoundBase* RespawnSound;

	UFUNCTION(BlueprintCallable, Category = "Game")
	void SetSpawnTransform(const FTransform& NewTransform);

	UFUNCTION(BlueprintCallable, Category = "Waves")
	void StartWave();

	UFUNCTION(BlueprintCallable, Category = "Waves")
	void OnEnemyKilled();

	UFUNCTION(BlueprintCallable, Category = "Game")
	void RespawnPlayer();

	UFUNCTION(BlueprintCallable, Category = "UI")
	void ShowGameOver();

protected:
	virtual void BeginPlay() override;

private:
	void SpawnNextEnemy();
	void ExecuteRespawn();

	int32 RemainingToSpawn = 0;
	FTimerHandle SpawnTimerHandle;
	FTimerHandle WaveDelayTimerHandle;
	FTimerHandle RespawnTimerHandle;

	UPROPERTY()
	UOrbHUDWidget* ActiveHUD = nullptr;
};
