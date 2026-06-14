// Copyright Epic Games, Inc. All Rights Reserved.


#include "ShooterWeapon.h"
#include "Kismet/KismetMathLibrary.h"
#include "Engine/World.h"
#include "ShooterProjectile.h"
#include "ShooterWeaponHolder.h"
#include "Components/SceneComponent.h"
#include "TimerManager.h"
#include "Animation/AnimInstance.h"
#include "Components/SkeletalMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Pawn.h"
#include "gamer.h"
#include "gamerCharacter.h"
#include "Camera/CameraComponent.h"

AShooterWeapon::AShooterWeapon()
{
	PrimaryActorTick.bCanEverTick = true;

	// create the root
	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));

	// create the first person mesh
	FirstPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("First Person Mesh"));
	FirstPersonMesh->SetupAttachment(RootComponent);

	FirstPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	FirstPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::FirstPerson);
	FirstPersonMesh->bOnlyOwnerSee = true;

	// create the third person mesh
	ThirdPersonMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("Third Person Mesh"));
	ThirdPersonMesh->SetupAttachment(RootComponent);

	ThirdPersonMesh->SetCollisionProfileName(FName("NoCollision"));
	ThirdPersonMesh->SetFirstPersonPrimitiveType(EFirstPersonPrimitiveType::WorldSpaceRepresentation);
	ThirdPersonMesh->bOwnerNoSee = true;
}

void AShooterWeapon::BeginPlay()
{
	Super::BeginPlay();

	// subscribe to the owner's destroyed delegate
	GetOwner()->OnDestroyed.AddDynamic(this, &AShooterWeapon::OnOwnerDestroyed);

	// cast the weapon owner
	WeaponOwner = Cast<IShooterWeaponHolder>(GetOwner());
	PawnOwner = Cast<APawn>(GetOwner());

	// fill the first ammo clip
	CurrentBullets = MagazineSize;

	// attach the meshes to the owner
	WeaponOwner->AttachWeaponMeshes(this);
}

void AShooterWeapon::EndPlay(EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);

	// clear the refire timer
	GetWorld()->GetTimerManager().ClearTimer(RefireTimer);
}

void AShooterWeapon::OnOwnerDestroyed(AActor* DestroyedActor)
{
	// ensure this weapon is destroyed when the owner is destroyed
	Destroy();
}

void AShooterWeapon::ActivateWeapon()
{
	// unhide this weapon
	SetActorHiddenInGame(false);

	// notify the owner
	WeaponOwner->OnWeaponActivated(this);
}

void AShooterWeapon::DeactivateWeapon()
{
	// ensure we're no longer firing this weapon while deactivated
	StopFiring();

	// hide the weapon
	SetActorHiddenInGame(true);

	// notify the owner
	WeaponOwner->OnWeaponDeactivated(this);
}

void AShooterWeapon::StartFiring()
{
	// raise the firing flag
	bIsFiring = true;

	// check how much time has passed since we last shot
	// this may be under the refire rate if the weapon shoots slow enough and the player is spamming the trigger
	const float TimeSinceLastShot = GetWorld()->GetTimeSeconds() - TimeOfLastShot;

	if (TimeSinceLastShot > RefireRate)
	{
		// fire the weapon right away
		Fire();

	} else {

		// if we're full auto, schedule the next shot
		if (bFullAuto)
		{
			GetWorld()->GetTimerManager().SetTimer(RefireTimer, this, &AShooterWeapon::Fire, TimeSinceLastShot, false);
		}

	}
}

void AShooterWeapon::StopFiring()
{
	// lower the firing flag
	bIsFiring = false;

	// clear the refire timer
	GetWorld()->GetTimerManager().ClearTimer(RefireTimer);
}

void AShooterWeapon::Fire()
{
	// ensure the player still wants to fire. They may have let go of the trigger
	if (!bIsFiring)
	{
		return;
	}
	
	// fire a projectile at the target
	FireProjectile(WeaponOwner->GetWeaponTargetLocation());

	// update the time of our last shot
	TimeOfLastShot = GetWorld()->GetTimeSeconds();

	// make noise so the AI perception system can hear us
	MakeNoise(ShotLoudness, PawnOwner, PawnOwner->GetActorLocation(), ShotNoiseRange, ShotNoiseTag);

	// are we full auto?
	if (bFullAuto)
	{
		// schedule the next shot
		GetWorld()->GetTimerManager().SetTimer(RefireTimer, this, &AShooterWeapon::Fire, RefireRate, false);
	} else {

		// for semi-auto weapons, schedule the cooldown notification
		GetWorld()->GetTimerManager().SetTimer(RefireTimer, this, &AShooterWeapon::FireCooldownExpired, RefireRate, false);

	}
}

void AShooterWeapon::FireCooldownExpired()
{
	// notify the owner
	WeaponOwner->OnSemiWeaponRefire();
}

void AShooterWeapon::FireProjectile(const FVector& TargetLocation)
{
	if (!ProjectileClass)
	{
		UE_LOG(Loggamer, Error, TEXT("Weapon %s cannot fire because ProjectileClass is not set."), *GetName());
		return;
	}

	// get the projectile transform
	FTransform ProjectileTransform = CalculateProjectileSpawnTransform(TargetLocation);
	
	// spawn the projectile
	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;
	SpawnParams.TransformScaleMethod = ESpawnActorScaleMethod::OverrideRootScale;
	SpawnParams.Owner = GetOwner();
	SpawnParams.Instigator = PawnOwner;

	AShooterProjectile* Projectile = GetWorld()->SpawnActor<AShooterProjectile>(ProjectileClass, ProjectileTransform, SpawnParams);
	if (Projectile)
	{
		Projectile->LaunchInDirection(ProjectileTransform.GetRotation().GetForwardVector());
	}
	else
	{
		UE_LOG(Loggamer, Error, TEXT("Weapon %s failed to spawn projectile class %s."), *GetName(), *GetNameSafe(ProjectileClass.Get()));
	}

	// play the firing montage
	WeaponOwner->PlayFiringMontage(FiringMontage);

	// add recoil
	WeaponOwner->AddWeaponRecoil(FiringRecoil);

	// consume bullets
	--CurrentBullets;

	// if the clip is depleted, reload it
	if (CurrentBullets <= 0)
	{
		CurrentBullets = MagazineSize;
	}

	// update the weapon HUD
	WeaponOwner->UpdateWeaponHUD(CurrentBullets, MagazineSize);
}

FTransform AShooterWeapon::CalculateProjectileSpawnTransform(const FVector& TargetLocation) const
{
	FVector MuzzleLoc = FVector::ZeroVector;
	const FVector AimDirection = GetOwnerAimDirection();
	FVector FireDirection = AimDirection;

	if (!MuzzleSocketName.IsNone() && FirstPersonMesh->DoesSocketExist(MuzzleSocketName))
	{
		const FTransform MuzzleTransform = FirstPersonMesh->GetSocketTransform(MuzzleSocketName);
		MuzzleLoc = MuzzleTransform.GetLocation();
		const FVector TargetDirection = (TargetLocation - MuzzleLoc).GetSafeNormal();
		if (!TargetDirection.IsNearlyZero() && FVector::DotProduct(TargetDirection, AimDirection) > 0.25f)
		{
			FireDirection = TargetDirection;
		}

		if (bDrawMuzzleDebug)
		{
			UE_LOG(Loggamer, Warning, TEXT("Weapon %s firing from muzzle socket '%s' at %s toward %s."), *GetName(), *MuzzleSocketName.ToString(), *MuzzleLoc.ToString(), *FireDirection.ToString());
			DrawDebugSphere(GetWorld(), MuzzleLoc, 10.0f, 12, FColor::Yellow, false, 2.0f);
		}
	}
	else if (const AgamerCharacter* CharacterOwner = Cast<AgamerCharacter>(PawnOwner))
	{
		if (const UCameraComponent* Camera = CharacterOwner->GetFirstPersonCameraComponent())
		{
			const FTransform CameraTransform = Camera->GetComponentTransform();
			MuzzleLoc = CameraTransform.TransformPosition(CameraFallbackMuzzleOffset);
			const FVector TargetDirection = (TargetLocation - MuzzleLoc).GetSafeNormal();
			if (!TargetDirection.IsNearlyZero() && FVector::DotProduct(TargetDirection, AimDirection) > 0.25f)
			{
				FireDirection = TargetDirection;
			}

			if (bDrawMuzzleDebug)
			{
				UE_LOG(Loggamer, Warning, TEXT("Weapon %s firing from first-person muzzle offset at %s toward %s."), *GetName(), *MuzzleLoc.ToString(), *FireDirection.ToString());
				DrawDebugSphere(GetWorld(), MuzzleLoc, 10.0f, 12, FColor::Yellow, false, 2.0f);
			}
		}
	}

	if (MuzzleLoc.IsNearlyZero())
	{
		const FTransform MuzzleTransform = GetMuzzleTransform();
		MuzzleLoc = MuzzleTransform.GetLocation();
		const FVector TargetDirection = (TargetLocation - MuzzleLoc).GetSafeNormal();
		if (!TargetDirection.IsNearlyZero() && FVector::DotProduct(TargetDirection, AimDirection) > 0.25f)
		{
			FireDirection = TargetDirection;
		}
	}

	// calculate the spawn location ahead of the muzzle
	FVector SpawnLoc = MuzzleLoc + (FireDirection * MuzzleOffset);

	const FVector ShotDirection = FireDirection.GetSafeNormal();
	const FRotator AimRot = ShotDirection.Rotation();

	if (bDrawMuzzleDebug)
	{
		DrawDebugLine(GetWorld(), SpawnLoc, SpawnLoc + ShotDirection * 500.0f, FColor::Red, false, 2.0f, 0, 3.0f);
	}

	// return the built transform
	return FTransform(AimRot, SpawnLoc, FVector::OneVector);
}

FTransform AShooterWeapon::GetMuzzleTransform() const
{
	if (!MuzzleSocketName.IsNone() && FirstPersonMesh->DoesSocketExist(MuzzleSocketName))
	{
		return FirstPersonMesh->GetSocketTransform(MuzzleSocketName);
	}

	if (const AgamerCharacter* CharacterOwner = Cast<AgamerCharacter>(PawnOwner))
	{
		if (const UCameraComponent* Camera = CharacterOwner->GetFirstPersonCameraComponent())
		{
			const FTransform CameraTransform = Camera->GetComponentTransform();
			const FVector WorldMuzzleLocation = CameraTransform.TransformPosition(CameraFallbackMuzzleOffset);

			if (bDrawMuzzleDebug)
			{
				UE_LOG(Loggamer, Warning, TEXT("Weapon %s has no valid muzzle socket named '%s'. Using camera fallback muzzle."), *GetName(), *MuzzleSocketName.ToString());
				DrawDebugSphere(GetWorld(), WorldMuzzleLocation, 10.0f, 12, FColor::Yellow, false, 2.0f);
			}

			return FTransform(CameraTransform.GetRotation(), WorldMuzzleLocation, FVector::OneVector);
		}
	}

	return FirstPersonMesh->GetComponentTransform();
}

FVector AShooterWeapon::GetMuzzleFireDirection(const FTransform& MuzzleTransform) const
{
	const FVector FireDirection = MuzzleTransform.GetRotation().RotateVector(GetLocalMuzzleDirection()).GetSafeNormal();

	if (bDrawMuzzleDebug)
	{
		DrawDebugLine(GetWorld(), MuzzleTransform.GetLocation(), MuzzleTransform.GetLocation() + FireDirection * 500.0f, FColor::Red, false, 2.0f, 0, 3.0f);
	}

	return FireDirection;
}

FVector AShooterWeapon::GetOwnerAimDirection() const
{
	if (const AgamerCharacter* CharacterOwner = Cast<AgamerCharacter>(PawnOwner))
	{
		if (const UCameraComponent* Camera = CharacterOwner->GetFirstPersonCameraComponent())
		{
			return Camera->GetForwardVector().GetSafeNormal();
		}
	}

	if (PawnOwner && PawnOwner->GetController())
	{
		return PawnOwner->GetControlRotation().Vector().GetSafeNormal();
	}

	if (PawnOwner)
	{
		return PawnOwner->GetActorForwardVector().GetSafeNormal();
	}

	return GetActorForwardVector().GetSafeNormal();
}

FVector AShooterWeapon::GetLocalMuzzleDirection() const
{
	switch (MuzzleForwardAxis)
	{
	case EMuzzleForwardAxis::NegativeX:
		return -FVector::ForwardVector;
	case EMuzzleForwardAxis::Y:
		return FVector::RightVector;
	case EMuzzleForwardAxis::NegativeY:
		return -FVector::RightVector;
	case EMuzzleForwardAxis::Z:
		return FVector::UpVector;
	case EMuzzleForwardAxis::NegativeZ:
		return -FVector::UpVector;
	default:
		return FVector::ForwardVector;
	}
}

const TSubclassOf<UAnimInstance>& AShooterWeapon::GetFirstPersonAnimInstanceClass() const
{
	return FirstPersonAnimInstanceClass;
}

const TSubclassOf<UAnimInstance>& AShooterWeapon::GetThirdPersonAnimInstanceClass() const
{
	return ThirdPersonAnimInstanceClass;
}
