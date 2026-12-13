#include "OrbEnemy.h"
#include "OrbEnemyController.h"
#include "OrbGameMode.h"
#include "OrbHealthOrb.h"
#include "Components/BoxComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystem.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AOrbEnemy::AOrbEnemy()
{
	BodyColor = FLinearColor(1.0f, 0.05f, 0.05f, 1.0f);
	MaxHealth = 30.0f;
	HealthPoints = 30.0f;

	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;
	AIControllerClass = AOrbEnemyController::StaticClass();

	if (GetCharacterMovement())
	{
		GetCharacterMovement()->MaxWalkSpeed = 300.0f;
	}

	PlayerDamagingBox = CreateDefaultSubobject<UBoxComponent>(TEXT("PlayerDamagingBox"));
	PlayerDamagingBox->SetupAttachment(RootComponent);
	PlayerDamagingBox->SetBoxExtent(FVector(55.0f, 55.0f, 90.0f));
	PlayerDamagingBox->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	PlayerDamagingBox->SetCollisionResponseToAllChannels(ECR_Ignore);
	PlayerDamagingBox->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	PlayerDamagingBox->SetGenerateOverlapEvents(true);

	HealthOrbClass = AOrbHealthOrb::StaticClass();

	static ConstructorHelpers::FObjectFinder<UParticleSystem> ExplosionPS(TEXT("/Game/Ressources/StarterContent/Particles/P_Explosion.P_Explosion"));
	if (ExplosionPS.Succeeded())
	{
		DeathExplosionEffect = ExplosionPS.Object;
	}

	const TCHAR* SpawnSoundPaths[] = {
		TEXT("/Game/Ressources/Audio/A_Enemy_Spawn_01.A_Enemy_Spawn_01"),
		TEXT("/Game/Ressources/Audio/A_Enemy_Spawn_02.A_Enemy_Spawn_02"),
		TEXT("/Game/Ressources/Audio/A_Enemy_Spawn_03.A_Enemy_Spawn_03")
	};
	for (const TCHAR* Path : SpawnSoundPaths)
	{
		ConstructorHelpers::FObjectFinder<USoundBase> Snd(Path);
		if (Snd.Succeeded())
		{
			SpawnSounds.Add(Snd.Object);
		}
	}

	const TCHAR* DeathSoundPaths[] = {
		TEXT("/Game/Ressources/Audio/A_Enemy_Dead_01.A_Enemy_Dead_01"),
		TEXT("/Game/Ressources/Audio/A_Enemy_Dead_02.A_Enemy_Dead_02"),
		TEXT("/Game/Ressources/Audio/A_Enemy_Dead_03.A_Enemy_Dead_03")
	};
	for (const TCHAR* Path : DeathSoundPaths)
	{
		ConstructorHelpers::FObjectFinder<USoundBase> Snd(Path);
		if (Snd.Succeeded())
		{
			DeathSounds.Add(Snd.Object);
		}
	}

	PlayerDamagingBox->OnComponentBeginOverlap.AddDynamic(this, &AOrbEnemy::OnDamageBoxBeginOverlap);
	PlayerDamagingBox->OnComponentEndOverlap.AddDynamic(this, &AOrbEnemy::OnDamageBoxEndOverlap);
}

void AOrbEnemy::BeginPlay()
{
	Super::BeginPlay();

	if (SpawnSounds.Num() > 0)
	{
		const int32 Idx = FMath::RandRange(0, SpawnSounds.Num() - 1);
		if (SpawnSounds[Idx])
		{
			UGameplayStatics::PlaySoundAtLocation(this, SpawnSounds[Idx], GetActorLocation(), 0.45f);
		}
	}
}

void AOrbEnemy::OnDamageBoxBeginOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || !OtherActor->ActorHasTag(TEXT("Player")) || IsDead)
	{
		return;
	}

	OverlappingPlayer = OtherActor;
	DamagePlayer();

	if (GetWorld())
	{
		GetWorldTimerManager().SetTimer(DamageTimerHandle, this, &AOrbEnemy::DamagePlayer, DamageInterval, true);
	}
}

void AOrbEnemy::OnDamageBoxEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor && OtherActor == OverlappingPlayer)
	{
		OverlappingPlayer = nullptr;
		if (GetWorld())
		{
			GetWorldTimerManager().ClearTimer(DamageTimerHandle);
		}
	}
}

void AOrbEnemy::DamagePlayer()
{
	if (IsDead || !IsValid(OverlappingPlayer))
	{
		if (GetWorld())
		{
			GetWorldTimerManager().ClearTimer(DamageTimerHandle);
		}
		return;
	}

	if (OverlappingPlayer->Implements<UOrbDamageable>())
	{
		IOrbDamageable::Execute_AffectHealth(OverlappingPlayer, -DamageAmount);
	}
}

void AOrbEnemy::HandleDeath_Implementation()
{
	if (GetWorld())
	{
		GetWorldTimerManager().ClearTimer(DamageTimerHandle);
	}

	if (DeathExplosionEffect)
	{
		UGameplayStatics::SpawnEmitterAtLocation(GetWorld(), DeathExplosionEffect, GetActorLocation(), FRotator::ZeroRotator, FVector(0.6f));
	}

	if (DeathSounds.Num() > 0)
	{
		const int32 Idx = FMath::RandRange(0, DeathSounds.Num() - 1);
		if (DeathSounds[Idx])
		{
			UGameplayStatics::PlaySoundAtLocation(this, DeathSounds[Idx], GetActorLocation(), 0.7f);
		}
	}

	if (HealthOrbClass && FMath::FRand() <= HealthOrbDropChance && GetWorld())
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
		GetWorld()->SpawnActor<AOrbHealthOrb>(HealthOrbClass, GetActorLocation() + FVector(0.0f, 0.0f, 20.0f), FRotator::ZeroRotator, SpawnParams);
	}

	if (AOrbGameMode* GM = Cast<AOrbGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		GM->OnEnemyKilled();
	}

	Destroy();
}
