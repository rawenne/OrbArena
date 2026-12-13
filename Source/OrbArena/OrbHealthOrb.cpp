#include "OrbHealthOrb.h"
#include "OrbDamageable.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/RotatingMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInterface.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AOrbHealthOrb::AOrbHealthOrb()
{
	PrimaryActorTick.bCanEverTick = false;

	OrbCollision = CreateDefaultSubobject<USphereComponent>(TEXT("OrbCollision"));
	OrbCollision->InitSphereRadius(50.0f);
	OrbCollision->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	OrbCollision->SetCollisionResponseToAllChannels(ECR_Ignore);
	OrbCollision->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	OrbCollision->SetGenerateOverlapEvents(true);
	RootComponent = OrbCollision;

	OrbMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("OrbMesh"));
	OrbMesh->SetupAttachment(OrbCollision);
	OrbMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OrbMesh->SetRelativeScale3D(FVector(0.5f));
	OrbMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -25.0f));

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Game/Ressources/StarterContent/Shapes/Shape_Sphere.Shape_Sphere"));
	if (SphereMesh.Succeeded())
	{
		OrbMesh->SetStaticMesh(SphereMesh.Object);
	}

	static ConstructorHelpers::FObjectFinder<UMaterialInterface> OrbMat(TEXT("/Game/OrbArena/Core/Materials/MI_Orb_Green.MI_Orb_Green"));
	if (OrbMat.Succeeded())
	{
		OrbMesh->SetMaterial(0, OrbMat.Object);
	}

	RotatingMovement = CreateDefaultSubobject<URotatingMovementComponent>(TEXT("RotatingMovement"));
	RotatingMovement->RotationRate = FRotator(0.0f, 90.0f, 0.0f);

	static ConstructorHelpers::FObjectFinder<USoundBase> PickupSnd(TEXT("/Game/Ressources/Audio/A_Hero_Respawn_01.A_Hero_Respawn_01"));
	if (PickupSnd.Succeeded())
	{
		PickupSound = PickupSnd.Object;
	}

	OrbCollision->OnComponentBeginOverlap.AddDynamic(this, &AOrbHealthOrb::OnOrbOverlap);
}

void AOrbHealthOrb::OnOrbOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (!OtherActor || !OtherActor->ActorHasTag(TEXT("Player")))
	{
		return;
	}

	if (OtherActor->Implements<UOrbDamageable>())
	{
		IOrbDamageable::Execute_AffectHealth(OtherActor, HealAmount);
		if (PickupSound)
		{
			UGameplayStatics::PlaySoundAtLocation(this, PickupSound, GetActorLocation(), 0.75f);
		}
		Destroy();
	}
}
