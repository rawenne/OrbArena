#include "OrbGun.h"
#include "OrbProjectile.h"
#include "Components/ArrowComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Sound/SoundBase.h"
#include "TimerManager.h"
#include "UObject/ConstructorHelpers.h"

AOrbGun::AOrbGun()
{
	PrimaryActorTick.bCanEverTick = false;

	GunMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("GunMesh"));
	GunMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RootComponent = GunMesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> RifleMesh(TEXT("/Game/Ressources/Rifle/Mesh/SM_Rifle.SM_Rifle"));
	if (RifleMesh.Succeeded())
	{
		GunMesh->SetStaticMesh(RifleMesh.Object);
	}

	ProjectileSpawnPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("ProjectileSpawnPoint"));
	ProjectileSpawnPoint->SetupAttachment(GunMesh);
	ProjectileSpawnPoint->SetRelativeLocation(FVector(70.0f, 0.0f, 10.0f));

	ProjectileClass = AOrbProjectile::StaticClass();

	const TCHAR* SoundPaths[] = {
		TEXT("/Game/Ressources/Audio/A_Projectile_Spawn_01.A_Projectile_Spawn_01"),
		TEXT("/Game/Ressources/Audio/A_Projectile_Spawn_02.A_Projectile_Spawn_02"),
		TEXT("/Game/Ressources/Audio/A_Projectile_Spawn_03.A_Projectile_Spawn_03")
	};
	for (const TCHAR* Path : SoundPaths)
	{
		ConstructorHelpers::FObjectFinder<USoundBase> Snd(Path);
		if (Snd.Succeeded())
		{
			FireSounds.Add(Snd.Object);
		}
	}
}

void AOrbGun::FireProjectile()
{
	if (!ProjectileClass || !GetWorld())
	{
		return;
	}

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.Instigator = GetInstigator();

	const FTransform SpawnTransform = ProjectileSpawnPoint
		? ProjectileSpawnPoint->GetComponentTransform()
		: GetActorTransform();

	GetWorld()->SpawnActor<AOrbProjectile>(ProjectileClass, SpawnTransform, SpawnParams);

	if (FireSounds.Num() > 0)
	{
		const int32 Idx = FMath::RandRange(0, FireSounds.Num() - 1);
		if (FireSounds[Idx])
		{
			UGameplayStatics::PlaySoundAtLocation(this, FireSounds[Idx], SpawnTransform.GetLocation(), 0.6f);
		}
	}
}

void AOrbGun::StartFiringProjectiles()
{
	if (!GetWorld())
	{
		return;
	}

	if (!GetWorldTimerManager().IsTimerActive(FireTimerHandle))
	{
		FireProjectile();
		const float Interval = (ProjectilesPerSecond > 0.0f) ? (1.0f / ProjectilesPerSecond) : 0.25f;
		GetWorldTimerManager().SetTimer(FireTimerHandle, this, &AOrbGun::FireProjectile, Interval, true);
	}
}

void AOrbGun::StopFiringProjectiles()
{
	if (GetWorld())
	{
		GetWorldTimerManager().ClearTimer(FireTimerHandle);
	}
}
