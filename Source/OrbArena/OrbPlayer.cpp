#include "OrbPlayer.h"
#include "OrbGun.h"
#include "OrbGameMode.h"
#include "Camera/CameraComponent.h"
#include "Components/CapsuleComponent.h"
#include "Components/ChildActorComponent.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/PlayerController.h"
#include "GameFramework/SpringArmComponent.h"
#include "InputAction.h"
#include "InputMappingContext.h"
#include "InputModifiers.h"
#include "Kismet/GameplayStatics.h"
#include "Kismet/KismetMathLibrary.h"
#include "Sound/SoundBase.h"
#include "UObject/ConstructorHelpers.h"

AOrbPlayer::AOrbPlayer()
{
	Tags.Add(TEXT("Player"));
	BodyColor = FLinearColor(0.0f, 0.3f, 1.0f, 1.0f);
	MaxHealth = 100.0f;
	HealthPoints = 100.0f;

	bUseControllerRotationYaw = true;
	if (GetCharacterMovement())
	{
		GetCharacterMovement()->bOrientRotationToMovement = false;
		GetCharacterMovement()->MaxWalkSpeed = 600.0f;
	}

	SelfieStick = CreateDefaultSubobject<USpringArmComponent>(TEXT("SelfieStick"));
	SelfieStick->SetupAttachment(RootComponent);
	SelfieStick->SetRelativeRotation(FRotator(-60.0f, 0.0f, 0.0f));
	SelfieStick->TargetArmLength = 1200.0f;
	SelfieStick->bInheritPitch = false;
	SelfieStick->bInheritYaw = false;
	SelfieStick->bInheritRoll = false;
	SelfieStick->bDoCollisionTest = false;

	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SelfieStick, USpringArmComponent::SocketName);

	Gun = CreateDefaultSubobject<UChildActorComponent>(TEXT("Gun"));
	Gun->SetupAttachment(RootComponent);
	Gun->SetRelativeLocation(FVector(40.0f, 20.0f, 35.0f));
	Gun->SetChildActorClass(AOrbGun::StaticClass());

	const TCHAR* HitSoundPaths[] = {
		TEXT("/Game/Ressources/Audio/A_Hero_Hit_01.A_Hero_Hit_01"),
		TEXT("/Game/Ressources/Audio/A_Hero_Hit_02.A_Hero_Hit_02"),
		TEXT("/Game/Ressources/Audio/A_Hero_Hit_03.A_Hero_Hit_03"),
		TEXT("/Game/Ressources/Audio/A_Hero_Hit_04.A_Hero_Hit_04")
	};
	for (const TCHAR* Path : HitSoundPaths)
	{
		ConstructorHelpers::FObjectFinder<USoundBase> Snd(Path);
		if (Snd.Succeeded())
		{
			HitSounds.Add(Snd.Object);
		}
	}

	static ConstructorHelpers::FObjectFinder<USoundBase> DeadSnd(TEXT("/Game/Ressources/Audio/A_Hero_Dead.A_Hero_Dead"));
	if (DeadSnd.Succeeded())
	{
		DeathSound = DeadSnd.Object;
	}
}

void AOrbPlayer::EnsureInputAssetsLoaded()
{
	if (!DefaultMappingContext)
	{
		DefaultMappingContext = LoadObject<UInputMappingContext>(nullptr, TEXT("/Game/OrbArena/Inputs/IMC_TopDown.IMC_TopDown"));
	}
	if (!IA_Move)
	{
		IA_Move = LoadObject<UInputAction>(nullptr, TEXT("/Game/OrbArena/Inputs/IA_Move.IA_Move"));
	}
	if (!IA_MouseMove)
	{
		IA_MouseMove = LoadObject<UInputAction>(nullptr, TEXT("/Game/OrbArena/Inputs/IA_MouseMove.IA_MouseMove"));
	}
	if (!IA_FireProjectile)
	{
		IA_FireProjectile = LoadObject<UInputAction>(nullptr, TEXT("/Game/OrbArena/Inputs/IA_FireProjectile.IA_FireProjectile"));
	}
	if (!IA_AutoFire)
	{
		IA_AutoFire = LoadObject<UInputAction>(nullptr, TEXT("/Game/OrbArena/Inputs/IA_AutoFire.IA_AutoFire"));
	}
}

void AOrbPlayer::BeginPlay()
{
	Super::BeginPlay();
	EnsureInputAssetsLoaded();

	if (Gun)
	{
		GunRef = Cast<AOrbGun>(Gun->GetChildActor());
		if (GunRef)
		{
			GunRef->SetInstigator(this);
		}
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(PC->GetLocalPlayer()))
		{
			if (DefaultMappingContext)
			{
				Subsystem->AddMappingContext(DefaultMappingContext, 0);
			}
		}

		PC->SetShowMouseCursor(true);
		FInputModeGameAndUI InputMode;
		InputMode.SetHideCursorDuringCapture(false);
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		PC->SetInputMode(InputMode);
	}

	if (AOrbGameMode* GM = Cast<AOrbGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		GM->SetSpawnTransform(GetActorTransform());
	}
}

void AOrbPlayer::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	EnsureInputAssetsLoaded();

	if (UEnhancedInputComponent* EnhancedInput = Cast<UEnhancedInputComponent>(PlayerInputComponent))
	{
		if (IA_Move)
		{
			EnhancedInput->BindAction(IA_Move, ETriggerEvent::Triggered, this, &AOrbPlayer::Move);
		}
		if (IA_MouseMove)
		{
			EnhancedInput->BindAction(IA_MouseMove, ETriggerEvent::Triggered, this, &AOrbPlayer::MouseMove);
		}
		if (IA_FireProjectile)
		{
			EnhancedInput->BindAction(IA_FireProjectile, ETriggerEvent::Started, this, &AOrbPlayer::StartFiring);
			EnhancedInput->BindAction(IA_FireProjectile, ETriggerEvent::Completed, this, &AOrbPlayer::StopFiring);
		}
		if (IA_AutoFire)
		{
			EnhancedInput->BindAction(IA_AutoFire, ETriggerEvent::Started, this, &AOrbPlayer::StartFiring);
			EnhancedInput->BindAction(IA_AutoFire, ETriggerEvent::Triggered, this, &AOrbPlayer::AutoFireTriggered);
			EnhancedInput->BindAction(IA_AutoFire, ETriggerEvent::Completed, this, &AOrbPlayer::AutoFireCompleted);
		}
	}
}

void AOrbPlayer::Move(const FInputActionValue& Value)
{
	if (IsDead)
	{
		return;
	}

	const FVector2D MoveVec = Value.Get<FVector2D>();
	AddMovementInput(FVector(0.0f, 1.0f, 0.0f), MoveVec.X);
	AddMovementInput(FVector(1.0f, 0.0f, 0.0f), MoveVec.Y);
}

void AOrbPlayer::MouseMove(const FInputActionValue& Value)
{
	if (IsDead)
	{
		return;
	}

	APlayerController* PC = Cast<APlayerController>(GetController());
	if (!PC)
	{
		return;
	}

	FVector WorldLocation, WorldDirection;
	if (PC->DeprojectMousePositionToWorld(WorldLocation, WorldDirection))
	{
		const FVector LineStart = WorldLocation;
		const FVector LineEnd = WorldLocation + WorldDirection * 10000.0f;
		const FPlane GroundPlane(GetActorLocation(), FVector(0.0f, 0.0f, 1.0f));
		const FVector Intersection = FMath::LinePlaneIntersection(LineStart, LineEnd, GroundPlane);

		const FRotator LookAt = UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), Intersection);
		FRotator NewControlRot = PC->GetControlRotation();
		NewControlRot.Yaw = LookAt.Yaw;
		PC->SetControlRotation(NewControlRot);
	}
}

void AOrbPlayer::StartFiring(const FInputActionValue& Value)
{
	if (!IsDead && GunRef)
	{
		GunRef->StartFiringProjectiles();
	}
}

void AOrbPlayer::StopFiring(const FInputActionValue& Value)
{
	if (GunRef)
	{
		GunRef->StopFiringProjectiles();
	}
}

void AOrbPlayer::AutoFireTriggered(const FInputActionValue& Value)
{
	if (IsDead)
	{
		return;
	}

	const FVector2D AimVec = Value.Get<FVector2D>();
	if (AimVec.IsNearlyZero(0.05f))
	{
		return;
	}

	if (APlayerController* PC = Cast<APlayerController>(GetController()))
	{
		const FVector AimDir(AimVec.Y, AimVec.X, 0.0f);
		const FRotator AimRot = AimDir.Rotation();
		FRotator NewControlRot = PC->GetControlRotation();
		NewControlRot.Yaw = AimRot.Yaw;
		PC->SetControlRotation(NewControlRot);
	}
}

void AOrbPlayer::AutoFireCompleted(const FInputActionValue& Value)
{
	if (GunRef)
	{
		GunRef->StopFiringProjectiles();
	}
}

void AOrbPlayer::OnDamaged_Implementation(float DamageTaken)
{
	if (HitSounds.Num() > 0)
	{
		const int32 Idx = FMath::RandRange(0, HitSounds.Num() - 1);
		if (HitSounds[Idx])
		{
			UGameplayStatics::PlaySoundAtLocation(this, HitSounds[Idx], GetActorLocation(), 0.75f);
		}
	}
}

void AOrbPlayer::HandleDeath_Implementation()
{
	if (GunRef)
	{
		GunRef->StopFiringProjectiles();
		GunRef->Destroy();
		GunRef = nullptr;
	}

	if (DeathSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, DeathSound, GetActorLocation(), 0.9f);
	}

	if (AOrbGameMode* GM = Cast<AOrbGameMode>(UGameplayStatics::GetGameMode(GetWorld())))
	{
		GM->RespawnPlayer();
	}

	Destroy();
}

void AOrbPlayer::ConfigureTopDownMappingContext(UInputMappingContext* IMC, UInputAction* MoveAction, UInputAction* AutoFireAction, UInputAction* FireAction, UInputAction* MouseMoveAction)
{
	if (!IMC)
	{
		return;
	}

	IMC->Modify();
	IMC->UnmapAll();

	auto AddNegate = [IMC](FEnhancedActionKeyMapping& Mapping)
	{
		UInputModifierNegate* Neg = NewObject<UInputModifierNegate>(IMC);
		Mapping.Modifiers.Add(Neg);
	};

	auto AddSwizzle = [IMC](FEnhancedActionKeyMapping& Mapping)
	{
		UInputModifierSwizzleAxis* Swiz = NewObject<UInputModifierSwizzleAxis>(IMC);
		Swiz->Order = EInputAxisSwizzle::YXZ;
		Mapping.Modifiers.Add(Swiz);
	};

	auto AddDeadZone = [IMC](FEnhancedActionKeyMapping& Mapping, float Lower)
	{
		UInputModifierDeadZone* DZ = NewObject<UInputModifierDeadZone>(IMC);
		DZ->LowerThreshold = Lower;
		Mapping.Modifiers.Add(DZ);
	};

	if (FireAction)
	{
		IMC->MapKey(FireAction, EKeys::LeftMouseButton);
		IMC->MapKey(FireAction, EKeys::Gamepad_RightTrigger);
	}

	if (MoveAction)
	{
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(MoveAction, EKeys::Gamepad_Left2D);
			AddDeadZone(M, 0.2f);
		}
		// Right (+X)
		IMC->MapKey(MoveAction, EKeys::D);
		// Left (-X) - both QWERTY (A) and AZERTY (Q)
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(MoveAction, EKeys::A);
			AddNegate(M);
		}
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(MoveAction, EKeys::Q);
			AddNegate(M);
		}
		// Up (+Y) - both QWERTY (W) and AZERTY (Z)
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(MoveAction, EKeys::W);
			AddSwizzle(M);
		}
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(MoveAction, EKeys::Z);
			AddSwizzle(M);
		}
		// Down (-Y)
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(MoveAction, EKeys::S);
			AddSwizzle(M);
			AddNegate(M);
		}
	}

	if (AutoFireAction)
	{
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(AutoFireAction, EKeys::Gamepad_Right2D);
			AddDeadZone(M, 0.2f);
		}
		IMC->MapKey(AutoFireAction, EKeys::Right);
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(AutoFireAction, EKeys::Left);
			AddNegate(M);
		}
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(AutoFireAction, EKeys::Up);
			AddSwizzle(M);
		}
		{
			FEnhancedActionKeyMapping& M = IMC->MapKey(AutoFireAction, EKeys::Down);
			AddSwizzle(M);
			AddNegate(M);
		}
	}

	if (MouseMoveAction)
	{
		IMC->MapKey(MouseMoveAction, EKeys::Mouse2D);
	}

	IMC->MarkPackageDirty();
}
