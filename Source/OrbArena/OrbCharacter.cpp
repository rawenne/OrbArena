#include "OrbCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "UObject/ConstructorHelpers.h"

AOrbCharacter::AOrbCharacter()
{
	PrimaryActorTick.bCanEverTick = false;

	USkeletalMeshComponent* CharMesh = GetMesh();
	if (CharMesh)
	{
		CharMesh->SetRelativeLocation(FVector(0.0f, 0.0f, -90.0f));
		CharMesh->SetRelativeRotation(FRotator(0.0f, -90.0f, 0.0f));

		static ConstructorHelpers::FObjectFinder<USkeletalMesh> MannyMesh(TEXT("/Game/Ressources/Character/SKM_Manny.SKM_Manny"));
		if (MannyMesh.Succeeded())
		{
			CharMesh->SetSkeletalMesh(MannyMesh.Object);
		}
	}
}

void AOrbCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ChangeBodyColor();
}

void AOrbCharacter::BeginPlay()
{
	Super::BeginPlay();
	HealthPoints = FMath::Clamp(HealthPoints, 0.0f, MaxHealth);
	ChangeBodyColor();
}

float AOrbCharacter::UpdateHealthPoints(float Delta)
{
	const float OldHealth = HealthPoints;
	HealthPoints = FMath::Clamp(HealthPoints + Delta, 0.0f, MaxHealth);

	if (Delta < 0.0f && HealthPoints < OldHealth && HealthPoints > 0.0f)
	{
		OnDamaged(OldHealth - HealthPoints);
	}

	UpdateIsDead();
	return HealthPoints;
}

void AOrbCharacter::UpdateIsDead()
{
	if (HealthPoints <= 0.0f && !IsDead)
	{
		IsDead = true;
		HandleDeath();
	}
}

void AOrbCharacter::HandleDeath_Implementation()
{
	// Overridden in child classes (AOrbPlayer, AOrbEnemy)
}

void AOrbCharacter::ChangeBodyColor()
{
	USkeletalMeshComponent* CharMesh = GetMesh();
	if (!CharMesh)
	{
		return;
	}

	const int32 NumMaterials = FMath::Min(2, CharMesh->GetNumMaterials());
	for (int32 Index = 0; Index < NumMaterials; ++Index)
	{
		UMaterialInstanceDynamic* DynMat = CharMesh->CreateAndSetMaterialInstanceDynamic(Index);
		if (DynMat)
		{
			DynMat->SetVectorParameterValue(TEXT("Tint"), BodyColor);
		}
	}
}

void AOrbCharacter::AffectHealth_Implementation(float Delta)
{
	if (!IsDead)
	{
		UpdateHealthPoints(Delta);
	}
}
