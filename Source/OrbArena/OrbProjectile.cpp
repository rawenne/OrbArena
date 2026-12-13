#include "OrbProjectile.h"
#include "OrbDamageable.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AOrbProjectile::AOrbProjectile()
{
	PrimaryActorTick.bCanEverTick = false;
	InitialLifeSpan = 3.0f;

	ProjectileCollision = CreateDefaultSubobject<USphereComponent>(TEXT("ProjectileCollision"));
	ProjectileCollision->InitSphereRadius(10.0f);
	ProjectileCollision->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
	ProjectileCollision->SetCollisionObjectType(ECC_WorldDynamic);
	ProjectileCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	ProjectileCollision->SetCollisionResponseToChannel(ECC_WorldStatic, ECR_Block);
	ProjectileCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	ProjectileCollision->SetNotifyRigidBodyCollision(true);
	ProjectileCollision->SetGenerateOverlapEvents(true);
	RootComponent = ProjectileCollision;

	LaserMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("LaserMesh"));
	LaserMesh->SetupAttachment(ProjectileCollision);
	LaserMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	LaserMesh->SetRelativeScale3D(FVector(0.55f, 0.14f, 0.14f));
	LaserMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -7.0f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Game/Ressources/StarterContent/Shapes/Shape_Sphere.Shape_Sphere"));
	if (SphereMesh.Succeeded())
	{
		LaserMesh->SetStaticMesh(SphereMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> LaserMat(TEXT("/Game/OrbArena/Core/Materials/MI_Laser_Blue.MI_Laser_Blue"));
	if (LaserMat.Succeeded())
	{
		LaserMesh->SetMaterial(0, LaserMat.Object);
	}

	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->InitialSpeed = 2000.0f;
	ProjectileMovement->MaxSpeed = 2000.0f;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
	ProjectileMovement->bRotationFollowsVelocity = true;

	static ConstructorHelpers::FObjectFinder<USoundBase> HitSnd(TEXT("/Game/Ressources/Audio/A_Projectile_Hit.A_Projectile_Hit"));
	if (HitSnd.Succeeded())
	{
		HitSound = HitSnd.Object;
	}

	ProjectileCollision->OnComponentBeginOverlap.AddDynamic(this, &AOrbProjectile::OnProjectileOverlap);
	ProjectileCollision->OnComponentHit.AddDynamic(this, &AOrbProjectile::OnProjectileHit);
}

void AOrbProjectile::OnProjectileOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || OtherActor == this || OtherActor->ActorHasTag(TEXT("Player")))
	{
		return;
	}

	if (OtherActor->Implements<UOrbDamageable>())
	{
		IOrbDamageable::Execute_AffectHealth(OtherActor, -Damage);
		if (HitSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation(), 0.7f);
		}
		Destroy();
	}
}

void AOrbProjectile::OnProjectileHit(UPrimitiveComponent* HitComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation(), 0.5f);
	}
	Destroy();
}
