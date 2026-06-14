// Copyright Epic Games, Inc. All Rights Reserved.

#include "ResourceMonsterCharacter.h"
#include "AIController.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AResourceMonsterCharacter::AResourceMonsterCharacter()
{
	PrimaryActorTick.bCanEverTick = true;
	AIControllerClass = AAIController::StaticClass();
	AutoPossessAI = EAutoPossessAI::PlacedInWorldOrSpawned;

	AttackRange = CreateDefaultSubobject<USphereComponent>(TEXT("Attack Range"));
	AttackRange->SetupAttachment(RootComponent);
	AttackRange->SetSphereRadius(150.0f);
	AttackRange->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	AttackRange->SetCollisionResponseToAllChannels(ECR_Ignore);
	AttackRange->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	TypeCore = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Type Core"));
	TypeCore->SetupAttachment(RootComponent);
	TypeCore->SetRelativeLocation(FVector(0.0f, 0.0f, 96.0f));
	TypeCore->SetRelativeScale3D(FVector(0.32f));
	TypeCore->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TypeCore->SetCastShadow(false);

	TypeMarkerA = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Type Marker A"));
	TypeMarkerA->SetupAttachment(RootComponent);
	TypeMarkerA->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TypeMarkerA->SetCastShadow(false);

	TypeMarkerB = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Type Marker B"));
	TypeMarkerB->SetupAttachment(RootComponent);
	TypeMarkerB->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TypeMarkerB->SetCastShadow(false);

	TypeMarkerC = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Type Marker C"));
	TypeMarkerC->SetupAttachment(RootComponent);
	TypeMarkerC->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TypeMarkerC->SetCastShadow(false);

	TypeGlow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Type Glow"));
	TypeGlow->SetupAttachment(RootComponent);
	TypeGlow->SetRelativeLocation(FVector(0.0f, 0.0f, 95.0f));
	TypeGlow->SetIntensity(900.0f);
	TypeGlow->SetAttenuationRadius(280.0f);
	TypeGlow->SetSourceRadius(45.0f);
	TypeGlow->bUseInverseSquaredFalloff = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BasicShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (SphereMesh.Succeeded())
	{
		TypeCore->SetStaticMesh(SphereMesh.Object);
		TypeMarkerC->SetStaticMesh(SphereMesh.Object);
	}
	if (CylinderMesh.Succeeded())
	{
		TypeMarkerA->SetStaticMesh(CylinderMesh.Object);
	}
	if (ConeMesh.Succeeded())
	{
		TypeMarkerB->SetStaticMesh(ConeMesh.Object);
	}
	else if (SphereMesh.Succeeded())
	{
		TypeMarkerB->SetStaticMesh(SphereMesh.Object);
	}
	if (BasicShapeMaterial.Succeeded())
	{
		TypeCore->SetMaterial(0, BasicShapeMaterial.Object);
		TypeMarkerA->SetMaterial(0, BasicShapeMaterial.Object);
		TypeMarkerB->SetMaterial(0, BasicShapeMaterial.Object);
		TypeMarkerC->SetMaterial(0, BasicShapeMaterial.Object);
	}

	GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;
}

void AResourceMonsterCharacter::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	ApplyTypeVisuals();
}

void AResourceMonsterCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (!GetController())
	{
		SpawnDefaultController();
	}

	ConfigureFromRarity(StrengthTier);
}

void AResourceMonsterCharacter::ConfigureFromRarity(EResourceRarity Rarity)
{
	StrengthTier = Rarity;
	const float Multiplier = GetRarityMultiplier();
	MaxHealth = BaseHealth * Multiplier * GetTypeHealthMultiplier();
	CurrentHealth = MaxHealth;
	GetCharacterMovement()->MaxWalkSpeed = (ChaseSpeed + (Multiplier - 1.0f) * 60.0f) * GetTypeSpeedMultiplier();
	AttackRange->SetSphereRadius(GetAttackRange());
	ApplyTypeVisuals();
}

void AResourceMonsterCharacter::ConfigureMonster(EResourceRarity Rarity, EResourceMonsterType Type)
{
	MonsterType = Type;
	ConfigureFromRarity(Rarity);
}

float AResourceMonsterCharacter::GetHealthPercent() const
{
	if (MaxHealth <= 0.0f)
	{
		return 0.0f;
	}

	return FMath::Clamp(CurrentHealth / MaxHealth, 0.0f, 1.0f);
}

void AResourceMonsterCharacter::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(this, 0);
	if (!PlayerPawn)
	{
		return;
	}

	const FVector Direction = PlayerPawn->GetActorLocation() - GetActorLocation();
	const float DistanceSquared = Direction.SizeSquared();

	UpdateAggroState(DistanceSquared);

	if (bDrawAggroDebug)
	{
		DrawDebugSphere(GetWorld(), GetActorLocation(), GetEffectiveAggroRadius(), 24, FColor::Red, false, 0.0f, 0, 2.0f);
	}

	if (bShowHealthBar)
	{
		DrawWorldHealthBar(PlayerPawn);
	}

	const float Time = GetWorld()->GetTimeSeconds();
	const float TypePulse = (FMath::Sin(Time * 4.0f) + 1.0f) * 0.5f;
	TypeCore->AddLocalRotation(FRotator(0.0f, (25.0f + GetTypeSpeedMultiplier() * 18.0f) * DeltaSeconds, 0.0f));
	TypeMarkerA->AddLocalRotation(FRotator(0.0f, 55.0f * DeltaSeconds, 0.0f));
	TypeMarkerB->AddLocalRotation(FRotator(0.0f, -70.0f * DeltaSeconds, 0.0f));
	TypeMarkerC->SetRelativeScale3D(FVector(0.12f + TypePulse * 0.04f));
	TypeGlow->SetIntensity(650.0f + TypePulse * 550.0f);

	if (!bIsAggro)
	{
		if (AAIController* AIController = Cast<AAIController>(GetController()))
		{
			AIController->StopMovement();
		}
		return;
	}

	if (!CanAttack(DistanceSquared))
	{
		AddMovementInput(Direction.GetSafeNormal(), 1.0f, true);
		return;
	}

	if (AAIController* AIController = Cast<AAIController>(GetController()))
	{
		AIController->StopMovement();
	}

	const float CurrentTime = GetWorld()->GetTimeSeconds();
	if (CurrentTime - LastAttackTime >= AttackCooldown)
	{
		LastAttackTime = CurrentTime;
		UGameplayStatics::ApplyDamage(PlayerPawn, GetScaledDamage(), GetController(), this, nullptr);
	}
}

float AResourceMonsterCharacter::TakeDamage(float Damage, FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser)
{
	const float AppliedDamage = Super::TakeDamage(Damage, DamageEvent, EventInstigator, DamageCauser);
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - Damage);
	bIsAggro = true;

	if (CurrentHealth <= 0.0f)
	{
		Destroy();
	}

	return AppliedDamage;
}

float AResourceMonsterCharacter::GetRarityMultiplier() const
{
	switch (StrengthTier)
	{
	case EResourceRarity::Uncommon:
		return 1.5f;
	case EResourceRarity::Rare:
		return 2.25f;
	case EResourceRarity::Epic:
		return 3.25f;
	case EResourceRarity::Legendary:
		return 5.0f;
	default:
		return 1.0f;
	}
}

float AResourceMonsterCharacter::GetTypeHealthMultiplier() const
{
	switch (MonsterType)
	{
	case EResourceMonsterType::Fast:
		return 0.7f;
	case EResourceMonsterType::Brute:
		return 2.0f;
	case EResourceMonsterType::Ranged:
		return 0.85f;
	default:
		return 1.0f;
	}
}

float AResourceMonsterCharacter::GetTypeDamageMultiplier() const
{
	switch (MonsterType)
	{
	case EResourceMonsterType::Fast:
		return 0.75f;
	case EResourceMonsterType::Brute:
		return 1.75f;
	case EResourceMonsterType::Ranged:
		return 1.25f;
	default:
		return 1.0f;
	}
}

float AResourceMonsterCharacter::GetTypeSpeedMultiplier() const
{
	switch (MonsterType)
	{
	case EResourceMonsterType::Fast:
		return 1.6f;
	case EResourceMonsterType::Brute:
		return 0.65f;
	case EResourceMonsterType::Ranged:
		return 0.9f;
	default:
		return 1.0f;
	}
}

float AResourceMonsterCharacter::GetScaledDamage() const
{
	return BaseDamage * GetRarityMultiplier() * GetTypeDamageMultiplier();
}

float AResourceMonsterCharacter::GetAttackRange() const
{
	return 150.0f;
}

float AResourceMonsterCharacter::GetEffectiveAggroRadius() const
{
	return FMath::Clamp(AggroRadius, 0.0f, 750.0f);
}

float AResourceMonsterCharacter::GetEffectiveLoseInterestRadius() const
{
	return FMath::Clamp(LoseInterestRadius, GetEffectiveAggroRadius(), 1100.0f);
}

FLinearColor AResourceMonsterCharacter::GetTypeColor() const
{
	switch (MonsterType)
	{
	case EResourceMonsterType::Fast:
		return FLinearColor(0.0f, 1.0f, 0.28f, 1.0f);
	case EResourceMonsterType::Brute:
		return FLinearColor(1.0f, 0.18f, 0.02f, 1.0f);
	case EResourceMonsterType::Ranged:
		return FLinearColor(0.18f, 0.42f, 1.0f, 1.0f);
	default:
		return FLinearColor(1.0f, 0.85f, 0.12f, 1.0f);
	}
}

void AResourceMonsterCharacter::ApplyTypeVisuals()
{
	TypeCore->SetVisibility(true, true);
	TypeMarkerA->SetVisibility(true, true);
	TypeMarkerB->SetVisibility(true, true);
	TypeMarkerC->SetVisibility(true, true);

	switch (MonsterType)
	{
	case EResourceMonsterType::Fast:
		GetMesh()->SetRelativeScale3D(FVector(0.82f, 0.82f, 0.95f));
		TypeCore->SetRelativeLocation(FVector(0.0f, 0.0f, 105.0f));
		TypeCore->SetRelativeScale3D(FVector(0.22f));
		TypeMarkerA->SetRelativeLocation(FVector(-38.0f, 0.0f, 78.0f));
		TypeMarkerA->SetRelativeRotation(FRotator(0.0f, 0.0f, 90.0f));
		TypeMarkerA->SetRelativeScale3D(FVector(0.05f, 0.05f, 0.65f));
		TypeMarkerB->SetRelativeLocation(FVector(38.0f, 0.0f, 78.0f));
		TypeMarkerB->SetRelativeRotation(FRotator(0.0f, 0.0f, -90.0f));
		TypeMarkerB->SetRelativeScale3D(FVector(0.12f, 0.12f, 0.42f));
		TypeMarkerC->SetRelativeLocation(FVector(0.0f, -42.0f, 74.0f));
		break;
	case EResourceMonsterType::Brute:
		GetMesh()->SetRelativeScale3D(FVector(1.34f, 1.34f, 1.22f));
		TypeCore->SetRelativeLocation(FVector(0.0f, 0.0f, 118.0f));
		TypeCore->SetRelativeScale3D(FVector(0.42f));
		TypeMarkerA->SetRelativeLocation(FVector(0.0f, 0.0f, 55.0f));
		TypeMarkerA->SetRelativeRotation(FRotator::ZeroRotator);
		TypeMarkerA->SetRelativeScale3D(FVector(0.78f, 0.78f, 0.18f));
		TypeMarkerB->SetRelativeLocation(FVector(-46.0f, 0.0f, 126.0f));
		TypeMarkerB->SetRelativeRotation(FRotator(0.0f, 0.0f, -22.0f));
		TypeMarkerB->SetRelativeScale3D(FVector(0.24f, 0.24f, 0.42f));
		TypeMarkerC->SetRelativeLocation(FVector(46.0f, 0.0f, 126.0f));
		TypeMarkerC->SetRelativeScale3D(FVector(0.2f));
		break;
	case EResourceMonsterType::Ranged:
		GetMesh()->SetRelativeScale3D(FVector(0.95f, 0.95f, 1.08f));
		TypeCore->SetRelativeLocation(FVector(0.0f, 0.0f, 132.0f));
		TypeCore->SetRelativeScale3D(FVector(0.28f));
		TypeMarkerA->SetRelativeLocation(FVector(0.0f, 0.0f, 172.0f));
		TypeMarkerA->SetRelativeRotation(FRotator(0.0f, 0.0f, 90.0f));
		TypeMarkerA->SetRelativeScale3D(FVector(0.85f, 0.85f, 0.018f));
		TypeMarkerB->SetRelativeLocation(FVector(0.0f, 42.0f, 118.0f));
		TypeMarkerB->SetRelativeRotation(FRotator(90.0f, 0.0f, 0.0f));
		TypeMarkerB->SetRelativeScale3D(FVector(0.18f, 0.18f, 0.45f));
		TypeMarkerC->SetRelativeLocation(FVector(0.0f, 80.0f, 118.0f));
		break;
	default:
		GetMesh()->SetRelativeScale3D(FVector(1.0f));
		TypeCore->SetRelativeLocation(FVector(0.0f, 0.0f, 112.0f));
		TypeCore->SetRelativeScale3D(FVector(0.28f));
		TypeMarkerA->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
		TypeMarkerA->SetRelativeRotation(FRotator::ZeroRotator);
		TypeMarkerA->SetRelativeScale3D(FVector(0.42f, 0.42f, 0.08f));
		TypeMarkerB->SetRelativeLocation(FVector(0.0f, 0.0f, 148.0f));
		TypeMarkerB->SetRelativeRotation(FRotator::ZeroRotator);
		TypeMarkerB->SetRelativeScale3D(FVector(0.18f, 0.18f, 0.34f));
		TypeMarkerC->SetRelativeLocation(FVector(0.0f, -48.0f, 104.0f));
		break;
	}

	TypeGlow->SetLightColor(GetTypeColor());
	ApplyTypeMaterial();
}

void AResourceMonsterCharacter::ApplyTypeMaterial()
{
	const FLinearColor TypeColor = GetTypeColor();
	UStaticMeshComponent* VisualComponents[] = {
		TypeCore,
		TypeMarkerA,
		TypeMarkerB,
		TypeMarkerC
	};

	for (UStaticMeshComponent* VisualComponent : VisualComponents)
	{
		if (!VisualComponent)
		{
			continue;
		}

		UMaterialInstanceDynamic* Material = VisualComponent->CreateAndSetMaterialInstanceDynamic(0);
		if (!Material)
		{
			continue;
		}

		Material->SetVectorParameterValue(TEXT("Color"), TypeColor);
		Material->SetVectorParameterValue(TEXT("BaseColor"), TypeColor);
		Material->SetVectorParameterValue(TEXT("EmissiveColor"), TypeColor);
		Material->SetScalarParameterValue(TEXT("EmissiveStrength"), 6.0f);
	}
}

void AResourceMonsterCharacter::DrawWorldHealthBar(APawn* PlayerPawn) const
{
	if (!GetWorld() || !PlayerPawn || MaxHealth <= 0.0f)
	{
		return;
	}

	const FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
	const FVector Right = FVector::CrossProduct(FVector::UpVector, ToPlayer.GetSafeNormal()).GetSafeNormal();
	if (Right.IsNearlyZero())
	{
		return;
	}

	const float HealthPercent = GetHealthPercent();
	const FVector Center = GetActorLocation() + FVector(0.0f, 0.0f, HealthBarHeight);
	const FVector Left = Center - Right * (HealthBarWidth * 0.5f);
	const FVector FillEnd = Left + Right * (HealthBarWidth * HealthPercent);

	if (HealthPercent > 0.0f)
	{
		DrawDebugLine(GetWorld(), Left, FillEnd, FColor::Red, false, 0.0f, 0, 8.0f);
	}
}

void AResourceMonsterCharacter::UpdateAggroState(float DistanceSquared)
{
	if (bIsAggro)
	{
		if (DistanceSquared > FMath::Square(GetEffectiveLoseInterestRadius()))
		{
			bIsAggro = false;
		}
	}
	else if (DistanceSquared <= FMath::Square(GetEffectiveAggroRadius()))
	{
		bIsAggro = true;
	}
}

bool AResourceMonsterCharacter::CanAttack(float DistanceSquared) const
{
	return DistanceSquared <= FMath::Square(AttackRange->GetScaledSphereRadius() * 1.25f);
}
