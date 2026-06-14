// Copyright Epic Games, Inc. All Rights Reserved.

#include "ResourcePickup.h"
#include "ResourceInventoryComponent.h"
#include "ResourceMonsterCharacter.h"
#include "Variant_Shooter/ShooterGameMode.h"
#include "Components/PointLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "GameFramework/Pawn.h"
#include "Kismet/GameplayStatics.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"
#include "UObject/UnrealType.h"

AResourcePickup::AResourcePickup()
{
	PrimaryActorTick.bCanEverTick = true;

	SceneRoot = CreateDefaultSubobject<USceneComponent>(TEXT("Scene Root"));
	RootComponent = SceneRoot;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(RootComponent);
	Mesh->SetStaticMesh(nullptr);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetVisibility(false, true);
	Mesh->SetHiddenInGame(true);

	CollectionRange = CreateDefaultSubobject<USphereComponent>(TEXT("Collection Range"));
	CollectionRange->SetupAttachment(RootComponent);
	CollectionRange->SetSphereRadius(300.0f);
	CollectionRange->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	CollectionRange->SetCollisionResponseToAllChannels(ECR_Ignore);
	CollectionRange->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);
	CollectionRange->SetGenerateOverlapEvents(true);

	ResourceCore = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Resource Core"));
	ResourceCore->SetupAttachment(RootComponent);
	ResourceCore->SetRelativeLocation(FVector(0.0f, 0.0f, 96.0f));
	ResourceCore->SetRelativeScale3D(FVector(0.3f));
	ResourceCore->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ResourceCore->SetCastShadow(false);

	GroundMarker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ground Marker"));
	GroundMarker->SetupAttachment(RootComponent);
	GroundMarker->SetRelativeLocation(FVector(0.0f, 0.0f, 2.0f));
	GroundMarker->SetRelativeScale3D(FVector(1.35f, 1.35f, 0.018f));
	GroundMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	GroundMarker->SetCastShadow(false);

	OfferingPedestal = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Offering Pedestal"));
	OfferingPedestal->SetupAttachment(RootComponent);
	OfferingPedestal->SetRelativeLocation(FVector(0.0f, 0.0f, 18.0f));
	OfferingPedestal->SetRelativeScale3D(FVector(0.62f, 0.62f, 0.28f));
	OfferingPedestal->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OfferingPedestal->SetCastShadow(true);

	OfferingPlate = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Offering Plate"));
	OfferingPlate->SetupAttachment(RootComponent);
	OfferingPlate->SetRelativeLocation(FVector(0.0f, 0.0f, 47.0f));
	OfferingPlate->SetRelativeScale3D(FVector(0.82f, 0.82f, 0.08f));
	OfferingPlate->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OfferingPlate->SetCastShadow(true);

	SecondaryMarker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Secondary Marker"));
	SecondaryMarker->SetupAttachment(RootComponent);
	SecondaryMarker->SetRelativeLocation(FVector(0.0f, 0.0f, 3.0f));
	SecondaryMarker->SetRelativeScale3D(FVector(1.8f, 1.8f, 0.012f));
	SecondaryMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SecondaryMarker->SetCastShadow(false);

	TertiaryMarker = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Tertiary Marker"));
	TertiaryMarker->SetupAttachment(RootComponent);
	TertiaryMarker->SetRelativeLocation(FVector(0.0f, 0.0f, 4.0f));
	TertiaryMarker->SetRelativeScale3D(FVector(2.25f, 2.25f, 0.01f));
	TertiaryMarker->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	TertiaryMarker->SetCastShadow(false);

	LightPillar = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Light Pillar"));
	LightPillar->SetupAttachment(RootComponent);
	LightPillar->SetRelativeLocation(FVector(0.0f, 0.0f, 190.0f));
	LightPillar->SetRelativeScale3D(FVector(0.12f, 0.12f, 2.8f));
	LightPillar->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	LightPillar->SetCastShadow(false);

	ResourceShardA = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Resource Shard A"));
	ResourceShardA->SetupAttachment(RootComponent);
	ResourceShardA->SetRelativeLocation(FVector(0.0f, 0.0f, 86.0f));
	ResourceShardA->SetRelativeRotation(FRotator(0.0f, 0.0f, 0.0f));
	ResourceShardA->SetRelativeScale3D(FVector(0.34f, 0.34f, 0.42f));
	ResourceShardA->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ResourceShardA->SetCastShadow(false);

	ResourceShardB = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Resource Shard B"));
	ResourceShardB->SetupAttachment(RootComponent);
	ResourceShardB->SetRelativeLocation(FVector(0.0f, 0.0f, 58.0f));
	ResourceShardB->SetRelativeRotation(FRotator(180.0f, 0.0f, 0.0f));
	ResourceShardB->SetRelativeScale3D(FVector(0.34f, 0.34f, 0.32f));
	ResourceShardB->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ResourceShardB->SetCastShadow(false);

	ResourceShardC = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Resource Shard C"));
	ResourceShardC->SetupAttachment(RootComponent);
	ResourceShardC->SetRelativeLocation(FVector(0.0f, 0.0f, 72.0f));
	ResourceShardC->SetRelativeRotation(FRotator(0.0f, 45.0f, 0.0f));
	ResourceShardC->SetRelativeScale3D(FVector(0.22f, 0.22f, 0.08f));
	ResourceShardC->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	ResourceShardC->SetCastShadow(false);

	OrbitRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Orbit Ring"));
	OrbitRing->SetupAttachment(RootComponent);
	OrbitRing->SetRelativeLocation(FVector(0.0f, 0.0f, 74.0f));
	OrbitRing->SetRelativeRotation(FRotator(0.0f, 0.0f, 90.0f));
	OrbitRing->SetRelativeScale3D(FVector(1.25f, 1.25f, 0.018f));
	OrbitRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OrbitRing->SetCastShadow(false);
	OrbitRing->SetVisibility(false);
	OrbitRing->SetHiddenInGame(true);

	PulseRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pulse Ring"));
	PulseRing->SetupAttachment(RootComponent);
	PulseRing->SetRelativeLocation(FVector(0.0f, 0.0f, 8.0f));
	PulseRing->SetRelativeScale3D(FVector(1.0f, 1.0f, 0.01f));
	PulseRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PulseRing->SetCastShadow(false);

	SparkA = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Spark A"));
	SparkA->SetupAttachment(RootComponent);
	SparkA->SetRelativeScale3D(FVector(0.055f));
	SparkA->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SparkA->SetCastShadow(false);

	SparkB = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Spark B"));
	SparkB->SetupAttachment(RootComponent);
	SparkB->SetRelativeScale3D(FVector(0.045f));
	SparkB->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SparkB->SetCastShadow(false);

	SparkC = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Spark C"));
	SparkC->SetupAttachment(RootComponent);
	SparkC->SetRelativeScale3D(FVector(0.04f));
	SparkC->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SparkC->SetCastShadow(false);

	ResourceGlow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Resource Glow"));
	ResourceGlow->SetupAttachment(RootComponent);
	ResourceGlow->SetRelativeLocation(FVector(0.0f, 0.0f, 120.0f));
	ResourceGlow->SetLightColor(FLinearColor(1.0f, 0.02f, 0.0f));
	ResourceGlow->SetIntensity(1800.0f);
	ResourceGlow->SetAttenuationRadius(420.0f);
	ResourceGlow->SetSourceRadius(55.0f);
	ResourceGlow->bUseInverseSquaredFalloff = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> ConeMesh(TEXT("/Engine/BasicShapes/Cone.Cone"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BasicShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (SphereMesh.Succeeded())
	{
		ResourceCore->SetStaticMesh(SphereMesh.Object);
	}
	if (CylinderMesh.Succeeded())
	{
		GroundMarker->SetStaticMesh(CylinderMesh.Object);
		OfferingPedestal->SetStaticMesh(CylinderMesh.Object);
		OfferingPlate->SetStaticMesh(CylinderMesh.Object);
		SecondaryMarker->SetStaticMesh(CylinderMesh.Object);
		TertiaryMarker->SetStaticMesh(CylinderMesh.Object);
		LightPillar->SetStaticMesh(CylinderMesh.Object);
		OrbitRing->SetStaticMesh(CylinderMesh.Object);
		PulseRing->SetStaticMesh(CylinderMesh.Object);
	}
	if (ConeMesh.Succeeded())
	{
		ResourceShardA->SetStaticMesh(ConeMesh.Object);
		ResourceShardB->SetStaticMesh(ConeMesh.Object);
		ResourceShardC->SetStaticMesh(ConeMesh.Object);
	}
	else if (SphereMesh.Succeeded())
	{
		ResourceShardA->SetStaticMesh(SphereMesh.Object);
		ResourceShardB->SetStaticMesh(SphereMesh.Object);
		ResourceShardC->SetStaticMesh(SphereMesh.Object);
	}
	if (SphereMesh.Succeeded())
	{
		SparkA->SetStaticMesh(SphereMesh.Object);
		SparkB->SetStaticMesh(SphereMesh.Object);
		SparkC->SetStaticMesh(SphereMesh.Object);
	}
	if (BasicShapeMaterial.Succeeded())
	{
		ResourceCore->SetMaterial(0, BasicShapeMaterial.Object);
		GroundMarker->SetMaterial(0, BasicShapeMaterial.Object);
		OfferingPedestal->SetMaterial(0, BasicShapeMaterial.Object);
		OfferingPlate->SetMaterial(0, BasicShapeMaterial.Object);
		SecondaryMarker->SetMaterial(0, BasicShapeMaterial.Object);
		TertiaryMarker->SetMaterial(0, BasicShapeMaterial.Object);
		LightPillar->SetMaterial(0, BasicShapeMaterial.Object);
		ResourceShardA->SetMaterial(0, BasicShapeMaterial.Object);
		ResourceShardB->SetMaterial(0, BasicShapeMaterial.Object);
		ResourceShardC->SetMaterial(0, BasicShapeMaterial.Object);
		OrbitRing->SetMaterial(0, BasicShapeMaterial.Object);
		PulseRing->SetMaterial(0, BasicShapeMaterial.Object);
		SparkA->SetMaterial(0, BasicShapeMaterial.Object);
		SparkB->SetMaterial(0, BasicShapeMaterial.Object);
		SparkC->SetMaterial(0, BasicShapeMaterial.Object);
	}
}

void AResourcePickup::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!bIsAvailable)
	{
		return;
	}

	const float RankSpeed = 1.0f + static_cast<float>(GetRarityRank()) * 0.15f;
	const float Rank = static_cast<float>(GetRarityRank());
	float BaseHeight = 74.0f;
	switch (Rarity)
	{
	case EResourceRarity::Uncommon:
		BaseHeight = 84.0f;
		break;
	case EResourceRarity::Rare:
		BaseHeight = 100.0f;
		break;
	case EResourceRarity::Epic:
		BaseHeight = 122.0f;
		break;
	case EResourceRarity::Legendary:
		BaseHeight = 150.0f;
		break;
	default:
		break;
	}

	const float Bob = FMath::Sin(GetWorld()->GetTimeSeconds() * 1.8f) * (1.5f + Rank * 1.25f);
	ResourceCore->SetRelativeLocation(FVector(0.0f, 0.0f, BaseHeight + Bob));
	ResourceShardA->SetRelativeLocation(FVector(0.0f, 0.0f, BaseHeight + 15.0f + Bob));
	ResourceShardB->SetRelativeLocation(FVector(0.0f, 0.0f, BaseHeight - 15.0f + Bob));
	ResourceShardC->SetRelativeLocation(FVector(0.0f, 0.0f, BaseHeight + Bob));
	ResourceCore->AddLocalRotation(FRotator(0.0f, (18.0f + Rank * 8.0f) * RankSpeed * DeltaSeconds, 0.0f));
	ResourceShardA->AddLocalRotation(FRotator(0.0f, (18.0f + Rank * 8.0f) * RankSpeed * DeltaSeconds, 0.0f));
	ResourceShardB->AddLocalRotation(FRotator(0.0f, (18.0f + Rank * 8.0f) * RankSpeed * DeltaSeconds, 0.0f));
	ResourceShardC->AddLocalRotation(FRotator(0.0f, (18.0f + Rank * 8.0f) * RankSpeed * DeltaSeconds, 0.0f));

	const float Time = GetWorld()->GetTimeSeconds();
	const float OrbitRadius = 52.0f + Rank * 14.0f;
	const float OrbitHeight = BaseHeight + 8.0f + Bob * 0.5f;
	const float OrbitSpeed = 1.7f + Rank * 0.22f;
	SparkA->SetRelativeLocation(FVector(FMath::Cos(Time * OrbitSpeed) * OrbitRadius, FMath::Sin(Time * OrbitSpeed) * OrbitRadius, OrbitHeight));
	SparkB->SetRelativeLocation(FVector(FMath::Cos(Time * OrbitSpeed + 2.094f) * OrbitRadius, FMath::Sin(Time * OrbitSpeed + 2.094f) * OrbitRadius, OrbitHeight + 18.0f));
	SparkC->SetRelativeLocation(FVector(FMath::Cos(Time * OrbitSpeed + 4.188f) * OrbitRadius, FMath::Sin(Time * OrbitSpeed + 4.188f) * OrbitRadius, OrbitHeight - 14.0f));

	const float Pulse = (FMath::Sin(Time * (2.8f + Rank * 0.25f)) + 1.0f) * 0.5f;
	const float PulseScale = 1.15f + Rank * 0.35f + Pulse * (0.7f + Rank * 0.12f);
	PulseRing->SetRelativeScale3D(FVector(PulseScale, PulseScale, 0.008f));
	PulseRing->SetRelativeRotation(FRotator(0.0f, Time * (30.0f + Rank * 8.0f), 0.0f));
	ResourceGlow->SetIntensity((950.0f + Rank * 1050.0f) * (0.75f + Pulse * 0.5f));

	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		TryCollectFromActor(PlayerPawn);
	}
}

void AResourcePickup::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);
	Mesh->SetStaticMesh(nullptr);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetVisibility(false, true);
	Mesh->SetHiddenInGame(true);
	ApplyResourceMaterial();
	UpdateVisualsForRarity();
}

void AResourcePickup::BeginPlay()
{
	Super::BeginPlay();

	Mesh->SetStaticMesh(nullptr);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetVisibility(false, true);
	Mesh->SetHiddenInGame(true);
	UpdateVisualsForRarity();
	ApplyResourceMaterial();
	CollectionRange->OnComponentBeginOverlap.AddDynamic(this, &AResourcePickup::OnCollectionOverlap);

	if (bSpawnGuardsOnBeginPlay)
	{
		SpawnGuardMonsters();
	}
}

void AResourcePickup::OnCollectionOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	TryCollectFromActor(OtherActor);
}

#if WITH_EDITOR
void AResourcePickup::PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent)
{
	Super::PostEditChangeProperty(PropertyChangedEvent);

	const FName ChangedPropertyName = PropertyChangedEvent.Property ? PropertyChangedEvent.Property->GetFName() : NAME_None;
	if (ChangedPropertyName == GET_MEMBER_NAME_CHECKED(AResourcePickup, Rarity) ||
		ChangedPropertyName == GET_MEMBER_NAME_CHECKED(AResourcePickup, Amount) ||
		ChangedPropertyName == NAME_None)
	{
		UpdateVisualsForRarity();
		ApplyResourceMaterial();
		SetResourceVisualsEnabled(bIsAvailable);
	}
}
#endif

int32 AResourcePickup::GetRarityRank() const
{
	return static_cast<int32>(Rarity);
}

FLinearColor AResourcePickup::GetRarityColor() const
{
	switch (Rarity)
	{
	case EResourceRarity::Uncommon:
		return FLinearColor(0.05f, 1.0f, 0.25f, 1.0f);
	case EResourceRarity::Rare:
		return FLinearColor(0.05f, 0.35f, 1.0f, 1.0f);
	case EResourceRarity::Epic:
		return FLinearColor(0.75f, 0.08f, 1.0f, 1.0f);
	case EResourceRarity::Legendary:
		return FLinearColor(1.0f, 0.62f, 0.04f, 1.0f);
	default:
		return FLinearColor(1.0f, 0.04f, 0.02f, 1.0f);
	}
}

void AResourcePickup::ApplyResourceMaterial()
{
	const FLinearColor ResourceColor = GetRarityColor();
	UStaticMeshComponent* VisualComponents[] = {
		Mesh,
		ResourceCore,
		GroundMarker,
		OfferingPedestal,
		OfferingPlate,
		SecondaryMarker,
		TertiaryMarker,
		LightPillar,
		ResourceShardA,
		ResourceShardB,
		ResourceShardC,
		OrbitRing,
		PulseRing,
		SparkA,
		SparkB,
		SparkC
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

		Material->SetVectorParameterValue(TEXT("Color"), ResourceColor);
		Material->SetVectorParameterValue(TEXT("BaseColor"), ResourceColor);
		Material->SetVectorParameterValue(TEXT("EmissiveColor"), ResourceColor);
		Material->SetScalarParameterValue(TEXT("EmissiveStrength"), 8.0f + static_cast<float>(GetRarityRank()) * 1.5f);
	}

	ResourceGlow->SetLightColor(ResourceColor);
}

void AResourcePickup::UpdateVisualsForRarity()
{
	SecondaryMarker->SetVisibility(false, true);
	TertiaryMarker->SetVisibility(false, true);
	LightPillar->SetVisibility(false, true);
	ResourceShardA->SetVisibility(true, true);
	ResourceShardB->SetVisibility(true, true);
	ResourceShardC->SetVisibility(true, true);
	OrbitRing->SetVisibility(false, true);
	PulseRing->SetVisibility(true, true);
	SparkA->SetVisibility(true, true);
	SparkB->SetVisibility(true, true);
	SparkC->SetVisibility(true, true);

	switch (Rarity)
	{
	case EResourceRarity::Uncommon:
		ResourceCore->SetRelativeLocation(FVector(0.0f, 0.0f, 84.0f));
		ResourceCore->SetRelativeScale3D(FVector(0.24f));
		ResourceShardA->SetRelativeScale3D(FVector(0.34f, 0.34f, 0.4f));
		ResourceShardB->SetRelativeScale3D(FVector(0.34f, 0.34f, 0.32f));
		ResourceShardC->SetRelativeScale3D(FVector(0.26f, 0.26f, 0.08f));
		OfferingPedestal->SetRelativeScale3D(FVector(0.72f, 0.72f, 0.34f));
		OfferingPlate->SetRelativeScale3D(FVector(0.95f, 0.95f, 0.08f));
		OfferingPlate->SetRelativeLocation(FVector(0.0f, 0.0f, 54.0f));
		GroundMarker->SetRelativeScale3D(FVector(1.25f, 1.25f, 0.012f));
		ResourceGlow->SetIntensity(1650.0f);
		ResourceGlow->SetAttenuationRadius(380.0f);
		break;
	case EResourceRarity::Rare:
		ResourceCore->SetRelativeLocation(FVector(0.0f, 0.0f, 100.0f));
		ResourceCore->SetRelativeScale3D(FVector(0.32f));
		ResourceShardA->SetRelativeScale3D(FVector(0.44f, 0.44f, 0.5f));
		ResourceShardB->SetRelativeScale3D(FVector(0.44f, 0.44f, 0.38f));
		ResourceShardC->SetRelativeScale3D(FVector(0.34f, 0.34f, 0.08f));
		OfferingPedestal->SetRelativeScale3D(FVector(0.86f, 0.86f, 0.44f));
		OfferingPlate->SetRelativeScale3D(FVector(1.12f, 1.12f, 0.09f));
		OfferingPlate->SetRelativeLocation(FVector(0.0f, 0.0f, 64.0f));
		GroundMarker->SetRelativeScale3D(FVector(1.6f, 1.6f, 0.012f));
		ResourceGlow->SetIntensity(2300.0f);
		ResourceGlow->SetAttenuationRadius(480.0f);
		break;
	case EResourceRarity::Epic:
		ResourceCore->SetRelativeLocation(FVector(0.0f, 0.0f, 122.0f));
		ResourceCore->SetRelativeScale3D(FVector(0.42f));
		ResourceShardA->SetRelativeScale3D(FVector(0.58f, 0.58f, 0.62f));
		ResourceShardB->SetRelativeScale3D(FVector(0.58f, 0.58f, 0.48f));
		ResourceShardC->SetRelativeScale3D(FVector(0.46f, 0.46f, 0.09f));
		OfferingPedestal->SetRelativeScale3D(FVector(1.02f, 1.02f, 0.58f));
		OfferingPlate->SetRelativeScale3D(FVector(1.34f, 1.34f, 0.1f));
		OfferingPlate->SetRelativeLocation(FVector(0.0f, 0.0f, 78.0f));
		GroundMarker->SetRelativeScale3D(FVector(1.9f, 1.9f, 0.012f));
		SecondaryMarker->SetVisibility(true, true);
		SecondaryMarker->SetRelativeScale3D(FVector(2.35f, 2.35f, 0.008f));
		OrbitRing->SetVisibility(true, true);
		OrbitRing->SetRelativeScale3D(FVector(0.95f, 0.95f, 0.012f));
		ResourceGlow->SetIntensity(3200.0f);
		ResourceGlow->SetAttenuationRadius(620.0f);
		break;
	case EResourceRarity::Legendary:
		ResourceCore->SetRelativeLocation(FVector(0.0f, 0.0f, 150.0f));
		ResourceCore->SetRelativeScale3D(FVector(0.52f));
		ResourceShardA->SetRelativeScale3D(FVector(0.74f, 0.74f, 0.78f));
		ResourceShardB->SetRelativeScale3D(FVector(0.74f, 0.74f, 0.6f));
		ResourceShardC->SetRelativeScale3D(FVector(0.6f, 0.6f, 0.1f));
		OfferingPedestal->SetRelativeScale3D(FVector(1.18f, 1.18f, 0.74f));
		OfferingPlate->SetRelativeScale3D(FVector(1.6f, 1.6f, 0.11f));
		OfferingPlate->SetRelativeLocation(FVector(0.0f, 0.0f, 94.0f));
		GroundMarker->SetRelativeScale3D(FVector(2.25f, 2.25f, 0.012f));
		SecondaryMarker->SetVisibility(true, true);
		SecondaryMarker->SetRelativeScale3D(FVector(2.8f, 2.8f, 0.008f));
		TertiaryMarker->SetVisibility(true, true);
		TertiaryMarker->SetRelativeScale3D(FVector(3.35f, 3.35f, 0.006f));
		OrbitRing->SetVisibility(true, true);
		OrbitRing->SetRelativeScale3D(FVector(1.25f, 1.25f, 0.012f));
		LightPillar->SetVisibility(true, true);
		LightPillar->SetRelativeScale3D(FVector(0.16f, 0.16f, 3.5f));
		ResourceGlow->SetIntensity(5200.0f);
		ResourceGlow->SetAttenuationRadius(850.0f);
		break;
	default:
		ResourceCore->SetRelativeLocation(FVector(0.0f, 0.0f, 74.0f));
		ResourceCore->SetRelativeScale3D(FVector(0.18f));
		ResourceShardA->SetRelativeScale3D(FVector(0.26f, 0.26f, 0.3f));
		ResourceShardB->SetRelativeScale3D(FVector(0.26f, 0.26f, 0.24f));
		ResourceShardC->SetRelativeScale3D(FVector(0.2f, 0.2f, 0.07f));
		OfferingPedestal->SetRelativeScale3D(FVector(0.58f, 0.58f, 0.24f));
		OfferingPlate->SetRelativeScale3D(FVector(0.78f, 0.78f, 0.07f));
		OfferingPlate->SetRelativeLocation(FVector(0.0f, 0.0f, 44.0f));
		GroundMarker->SetRelativeScale3D(FVector(0.95f, 0.95f, 0.012f));
		ResourceGlow->SetIntensity(950.0f);
		ResourceGlow->SetAttenuationRadius(290.0f);
		break;
	}
}

void AResourcePickup::SetResourceVisualsEnabled(bool bEnabled)
{
	ResourceCore->SetVisibility(bEnabled, true);
	GroundMarker->SetVisibility(bEnabled, true);
	OfferingPedestal->SetVisibility(bEnabled, true);
	OfferingPlate->SetVisibility(bEnabled, true);
	SecondaryMarker->SetVisibility(bEnabled && Rarity >= EResourceRarity::Epic, true);
	TertiaryMarker->SetVisibility(bEnabled && Rarity == EResourceRarity::Legendary, true);
	LightPillar->SetVisibility(bEnabled && Rarity == EResourceRarity::Legendary, true);
	ResourceShardA->SetVisibility(bEnabled, true);
	ResourceShardB->SetVisibility(bEnabled, true);
	ResourceShardC->SetVisibility(bEnabled, true);
	OrbitRing->SetVisibility(bEnabled && Rarity >= EResourceRarity::Epic, true);
	PulseRing->SetVisibility(bEnabled, true);
	SparkA->SetVisibility(bEnabled, true);
	SparkB->SetVisibility(bEnabled, true);
	SparkC->SetVisibility(bEnabled, true);
	ResourceGlow->SetVisibility(bEnabled, true);
}

EResourceMonsterType AResourcePickup::PickMonsterType() const
{
	if (!bRandomizeMonsterTypes)
	{
		return EResourceMonsterType::Grunt;
	}

	TArray<EResourceMonsterType> AvailableTypes;
	AvailableTypes.Add(EResourceMonsterType::Grunt);

	if (StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, TEXT("/Game/myproject/BP_Monster_Fast.BP_Monster_Fast_C")))
	{
		AvailableTypes.Add(EResourceMonsterType::Fast);
	}

	if (StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, TEXT("/Game/myproject/BP_Monster_Brute.BP_Monster_Brute_C")))
	{
		AvailableTypes.Add(EResourceMonsterType::Brute);
	}

	if (StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, TEXT("/Game/myproject/BP_Monster_Ranged.BP_Monster_Ranged_C")))
	{
		AvailableTypes.Add(EResourceMonsterType::Ranged);
	}

	return AvailableTypes[FMath::RandRange(0, AvailableTypes.Num() - 1)];
}

TSubclassOf<AResourceMonsterCharacter> AResourcePickup::ResolveMonsterClass(EResourceMonsterType Type) const
{
	if (MonsterClass)
	{
		return MonsterClass;
	}

	if (UClass* BaseVisualMonsterClass = StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, TEXT("/Game/myproject/BP_ResourceMonster.BP_ResourceMonster_C")))
	{
		return BaseVisualMonsterClass;
	}

	const TCHAR* MonsterPath = TEXT("/Game/myproject/BP_Monster_Grunt.BP_Monster_Grunt_C");
	switch (Type)
	{
	case EResourceMonsterType::Fast:
		MonsterPath = TEXT("/Game/myproject/BP_Monster_Fast.BP_Monster_Fast_C");
		break;
	case EResourceMonsterType::Brute:
		MonsterPath = TEXT("/Game/myproject/BP_Monster_Brute.BP_Monster_Brute_C");
		break;
	case EResourceMonsterType::Ranged:
		MonsterPath = TEXT("/Game/myproject/BP_Monster_Ranged.BP_Monster_Ranged_C");
		break;
	default:
		break;
	}

	if (UClass* MonsterClassForType = StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, MonsterPath))
	{
		return MonsterClassForType;
	}

	if (UClass* GruntClass = StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, TEXT("/Game/myproject/BP_Monster_Grunt.BP_Monster_Grunt_C")))
	{
		return GruntClass;
	}

	return nullptr;
}

void AResourcePickup::SetAvailable(bool bNewAvailable)
{
	bIsAvailable = bNewAvailable;

	Mesh->SetStaticMesh(nullptr);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Mesh->SetVisibility(false, true);
	Mesh->SetHiddenInGame(true);
	CollectionRange->SetCollisionEnabled(bIsAvailable ? ECollisionEnabled::QueryOnly : ECollisionEnabled::NoCollision);
	CollectionRange->SetGenerateOverlapEvents(bIsAvailable);
	SetResourceVisualsEnabled(bIsAvailable);
}

bool AResourcePickup::TryCollectFromActor(AActor* OtherActor)
{
	if (!bIsAvailable || !OtherActor)
	{
		return false;
	}

	const APawn* Pawn = Cast<APawn>(OtherActor);
	const AActor* PlayerActor = Pawn ? OtherActor : nullptr;
	if (!PlayerActor)
	{
		return false;
	}

	const FVector Delta = PlayerActor->GetActorLocation() - GetActorLocation();
	const float MaxCollectDistance = CollectionRange ? CollectionRange->GetScaledSphereRadius() : 300.0f;
	if (Delta.SizeSquared() > FMath::Square(MaxCollectDistance))
	{
		return false;
	}

	UResourceInventoryComponent* Inventory = OtherActor->FindComponentByClass<UResourceInventoryComponent>();
	if (!Inventory)
	{
		return false;
	}

	Inventory->AddResource(Rarity, Amount);

	if (AShooterGameMode* ShooterGameMode = Cast<AShooterGameMode>(UGameplayStatics::GetGameMode(this)))
	{
		ShooterGameMode->NotifyResourcePickupCollected(this);
	}

	Destroy();
	return true;
}

void AResourcePickup::RespawnResource()
{
	SetAvailable(true);

	if (bSpawnGuardsOnBeginPlay)
	{
		SpawnGuardMonsters();
	}
}

void AResourcePickup::SpawnGuardMonsters()
{
	const int32 MonsterCount = FMath::Max(1, BaseMonsterCount + GetRarityRank());
	UE_LOG(LogTemp, Warning, TEXT("%s spawning %d guard monsters for rarity rank %d."), *GetName(), MonsterCount, GetRarityRank());

	for (int32 Index = 0; Index < MonsterCount; ++Index)
	{
		const EResourceMonsterType PickedType = PickMonsterType();
		const TSubclassOf<AResourceMonsterCharacter> ResolvedMonsterClass = ResolveMonsterClass(PickedType);
		if (!ResolvedMonsterClass)
		{
			UE_LOG(LogTemp, Error, TEXT("%s could not resolve a monster class for type %d."), *GetName(), static_cast<int32>(PickedType));
			continue;
		}

		const float Angle = (2.0f * PI * Index) / FMath::Max(1, MonsterCount);
		const float Distance = FMath::FRandRange(SpawnRadius * 0.35f, SpawnRadius);
		const FVector Offset(FMath::Cos(Angle) * Distance, FMath::Sin(Angle) * Distance, 80.0f);
		const FTransform SpawnTransform(GetActorRotation(), GetActorLocation() + Offset);

		FActorSpawnParameters SpawnParams;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		AResourceMonsterCharacter* Monster = GetWorld()->SpawnActor<AResourceMonsterCharacter>(ResolvedMonsterClass, SpawnTransform, SpawnParams);
		if (!Monster)
		{
			if (UClass* BaseVisualMonsterClass = StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, TEXT("/Game/myproject/BP_ResourceMonster.BP_ResourceMonster_C")))
			{
				UE_LOG(LogTemp, Warning, TEXT("SpawnActor failed for %s. Trying BP_ResourceMonster fallback."), *GetNameSafe(ResolvedMonsterClass.Get()));
				Monster = GetWorld()->SpawnActor<AResourceMonsterCharacter>(BaseVisualMonsterClass, SpawnTransform, SpawnParams);
			}
		}

		if (Monster)
		{
			Monster->ConfigureMonster(Rarity, PickedType);
			UE_LOG(LogTemp, Warning, TEXT("Spawned %s as type %d at %s."), *GetNameSafe(Monster), static_cast<int32>(PickedType), *SpawnTransform.GetLocation().ToString());
		}
		else
		{
			UE_LOG(LogTemp, Error, TEXT("SpawnActor failed for %s type %d at %s."), *GetNameSafe(ResolvedMonsterClass.Get()), static_cast<int32>(PickedType), *SpawnTransform.GetLocation().ToString());
		}
	}
}
