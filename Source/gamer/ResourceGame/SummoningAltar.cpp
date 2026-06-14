// Copyright Epic Games, Inc. All Rights Reserved.

#include "SummoningAltar.h"
#include "AltarPanelWidget.h"
#include "ResourceInventoryComponent.h"
#include "Components/ArrowComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/TextRenderComponent.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/PlayerController.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "InputCoreTypes.h"
#include "gamerPlayerController.h"
#include "Variant_Shooter/ShooterPlayerController.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/UnrealType.h"
#include "UObject/ConstructorHelpers.h"

ASummoningAltar::ASummoningAltar()
{
	PrimaryActorTick.bCanEverTick = true;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	RootComponent = Mesh;
	Mesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);

	UseRange = CreateDefaultSubobject<USphereComponent>(TEXT("Use Range"));
	UseRange->SetupAttachment(RootComponent);
	UseRange->SetSphereRadius(180.0f);
	UseRange->SetCollisionEnabled(ECollisionEnabled::QueryOnly);
	UseRange->SetCollisionResponseToAllChannels(ECR_Ignore);
	UseRange->SetCollisionResponseToChannel(ECC_Pawn, ECR_Overlap);

	SummonPoint = CreateDefaultSubobject<UArrowComponent>(TEXT("Summon Point"));
	SummonPoint->SetupAttachment(RootComponent);
	SummonPoint->SetRelativeLocation(FVector(180.0f, 0.0f, 0.0f));

	RitualRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ritual Ring"));
	RitualRing->SetupAttachment(RootComponent);
	RitualRing->SetRelativeLocation(FVector(0.0f, 0.0f, 5.0f));
	RitualRing->SetRelativeScale3D(FVector(4.0f, 4.0f, 0.025f));
	RitualRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RitualRing->SetCastShadow(false);

	InnerRitualRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Inner Ritual Ring"));
	InnerRitualRing->SetupAttachment(RootComponent);
	InnerRitualRing->SetRelativeLocation(FVector(0.0f, 0.0f, 10.0f));
	InnerRitualRing->SetRelativeScale3D(FVector(1.8f, 1.8f, 0.02f));
	InnerRitualRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	InnerRitualRing->SetCastShadow(false);

	OuterRitualRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Outer Ritual Ring"));
	OuterRitualRing->SetupAttachment(RootComponent);
	OuterRitualRing->SetRelativeLocation(FVector(0.0f, 0.0f, 3.0f));
	OuterRitualRing->SetRelativeScale3D(FVector(5.4f, 5.4f, 0.018f));
	OuterRitualRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	OuterRitualRing->SetCastShadow(false);

	AltarCore = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Altar Core"));
	AltarCore->SetupAttachment(RootComponent);
	AltarCore->SetRelativeLocation(FVector(0.0f, 0.0f, 145.0f));
	AltarCore->SetRelativeScale3D(FVector(0.45f));
	AltarCore->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	AltarCore->SetCastShadow(false);

	PlatformBase = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform Base"));
	PlatformBase->SetupAttachment(RootComponent);
	PlatformBase->SetRelativeLocation(FVector(0.0f, 0.0f, -18.0f));
	PlatformBase->SetRelativeScale3D(FVector(7.0f, 7.0f, 0.18f));
	PlatformBase->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PlatformBase->SetCastShadow(false);

	PlatformTop = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Platform Top"));
	PlatformTop->SetupAttachment(RootComponent);
	PlatformTop->SetRelativeLocation(FVector(0.0f, 0.0f, 2.0f));
	PlatformTop->SetRelativeScale3D(FVector(5.2f, 5.2f, 0.12f));
	PlatformTop->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PlatformTop->SetCastShadow(false);

	FloorRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Floor Ring"));
	FloorRing->SetupAttachment(RootComponent);
	FloorRing->SetRelativeLocation(FVector(0.0f, 0.0f, 0.0f));
	FloorRing->SetRelativeScale3D(FVector(6.6f, 6.6f, 0.03f));
	FloorRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FloorRing->SetCastShadow(false);

	PillarNorthWest = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pillar North West"));
	PillarNorthWest->SetupAttachment(RootComponent);
	PillarNorthWest->SetRelativeLocation(FVector(-220.0f, -220.0f, 95.0f));
	PillarNorthWest->SetRelativeScale3D(FVector(0.18f, 0.18f, 2.8f));
	PillarNorthWest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PillarNorthWest->SetCastShadow(false);

	PillarNorthEast = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pillar North East"));
	PillarNorthEast->SetupAttachment(RootComponent);
	PillarNorthEast->SetRelativeLocation(FVector(-220.0f, 220.0f, 95.0f));
	PillarNorthEast->SetRelativeScale3D(FVector(0.18f, 0.18f, 2.8f));
	PillarNorthEast->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PillarNorthEast->SetCastShadow(false);

	PillarSouthWest = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pillar South West"));
	PillarSouthWest->SetupAttachment(RootComponent);
	PillarSouthWest->SetRelativeLocation(FVector(220.0f, -220.0f, 95.0f));
	PillarSouthWest->SetRelativeScale3D(FVector(0.18f, 0.18f, 2.8f));
	PillarSouthWest->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PillarSouthWest->SetCastShadow(false);

	PillarSouthEast = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Pillar South East"));
	PillarSouthEast->SetupAttachment(RootComponent);
	PillarSouthEast->SetRelativeLocation(FVector(220.0f, 220.0f, 95.0f));
	PillarSouthEast->SetRelativeScale3D(FVector(0.18f, 0.18f, 2.8f));
	PillarSouthEast->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	PillarSouthEast->SetCastShadow(false);

	SummonBeam = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Summon Beam"));
	SummonBeam->SetupAttachment(RootComponent);
	SummonBeam->SetRelativeLocation(FVector(0.0f, 0.0f, 235.0f));
	SummonBeam->SetRelativeScale3D(FVector(0.16f, 0.16f, 3.2f));
	SummonBeam->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	SummonBeam->SetCastShadow(false);

	EnergyOrbA = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Energy Orb A"));
	EnergyOrbA->SetupAttachment(RootComponent);
	EnergyOrbA->SetRelativeScale3D(FVector(0.09f));
	EnergyOrbA->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EnergyOrbA->SetCastShadow(false);

	EnergyOrbB = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Energy Orb B"));
	EnergyOrbB->SetupAttachment(RootComponent);
	EnergyOrbB->SetRelativeScale3D(FVector(0.075f));
	EnergyOrbB->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EnergyOrbB->SetCastShadow(false);

	EnergyOrbC = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Energy Orb C"));
	EnergyOrbC->SetupAttachment(RootComponent);
	EnergyOrbC->SetRelativeScale3D(FVector(0.065f));
	EnergyOrbC->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	EnergyOrbC->SetCastShadow(false);

	AltarGlow = CreateDefaultSubobject<UPointLightComponent>(TEXT("Altar Glow"));
	AltarGlow->SetupAttachment(RootComponent);
	AltarGlow->SetRelativeLocation(FVector(0.0f, 0.0f, 150.0f));
	AltarGlow->SetLightColor(FLinearColor(1.0f, 0.02f, 0.0f));
	AltarGlow->SetIntensity(4500.0f);
	AltarGlow->SetAttenuationRadius(900.0f);
	AltarGlow->SetSourceRadius(95.0f);
	AltarGlow->bUseInverseSquaredFalloff = false;

	InteractionPrompt = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Interaction Prompt"));
	InteractionPrompt->SetupAttachment(RootComponent);
	InteractionPrompt->SetRelativeLocation(FVector(0.0f, 0.0f, 300.0f));
	InteractionPrompt->SetWorldSize(26.0f);
	InteractionPrompt->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	InteractionPrompt->SetTextRenderColor(FColor::White);
	InteractionPrompt->SetText(FText::FromString(TEXT("E")));
	InteractionPrompt->SetVisibility(false);
	InteractionPrompt->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	OfferTitleText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Offer Title Text"));
	OfferTitleText->SetupAttachment(RootComponent);
	OfferTitleText->SetRelativeLocation(FVector(0.0f, 0.0f, 345.0f));
	OfferTitleText->SetWorldSize(20.0f);
	OfferTitleText->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	OfferTitleText->SetTextRenderColor(FColor::White);
	OfferTitleText->SetText(PanelTitle);
	OfferTitleText->SetVisibility(false);
	OfferTitleText->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	OfferListText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Offer List Text"));
	OfferListText->SetupAttachment(RootComponent);
	OfferListText->SetRelativeLocation(FVector(0.0f, 0.0f, 315.0f));
	OfferListText->SetWorldSize(16.0f);
	OfferListText->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	OfferListText->SetTextRenderColor(FColor::White);
	OfferListText->SetText(FText::GetEmpty());
	OfferListText->SetVisibility(false);
	OfferListText->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	OfferHintText = CreateDefaultSubobject<UTextRenderComponent>(TEXT("Offer Hint Text"));
	OfferHintText->SetupAttachment(RootComponent);
	OfferHintText->SetRelativeLocation(FVector(0.0f, 0.0f, 285.0f));
	OfferHintText->SetWorldSize(14.0f);
	OfferHintText->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	OfferHintText->SetTextRenderColor(FColor::Yellow);
	OfferHintText->SetText(FText::FromString(TEXT("Up/Down select  Enter buy  E close")));
	OfferHintText->SetVisibility(false);
	OfferHintText->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	static ConstructorHelpers::FObjectFinder<UStaticMesh> SphereMesh(TEXT("/Engine/BasicShapes/Sphere.Sphere"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CylinderMesh(TEXT("/Engine/BasicShapes/Cylinder.Cylinder"));
	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BasicShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));
	if (SphereMesh.Succeeded())
	{
		AltarCore->SetStaticMesh(SphereMesh.Object);
		EnergyOrbA->SetStaticMesh(SphereMesh.Object);
		EnergyOrbB->SetStaticMesh(SphereMesh.Object);
		EnergyOrbC->SetStaticMesh(SphereMesh.Object);
	}
	if (CubeMesh.Succeeded())
	{
		PlatformBase->SetStaticMesh(CubeMesh.Object);
		PlatformTop->SetStaticMesh(CubeMesh.Object);
		PillarNorthWest->SetStaticMesh(CubeMesh.Object);
		PillarNorthEast->SetStaticMesh(CubeMesh.Object);
		PillarSouthWest->SetStaticMesh(CubeMesh.Object);
		PillarSouthEast->SetStaticMesh(CubeMesh.Object);
		FloorRing->SetStaticMesh(CubeMesh.Object);
	}
	if (CylinderMesh.Succeeded())
	{
		RitualRing->SetStaticMesh(CylinderMesh.Object);
		InnerRitualRing->SetStaticMesh(CylinderMesh.Object);
		OuterRitualRing->SetStaticMesh(CylinderMesh.Object);
		SummonBeam->SetStaticMesh(CylinderMesh.Object);
	}
	if (BasicShapeMaterial.Succeeded())
	{
		RitualRing->SetMaterial(0, BasicShapeMaterial.Object);
		InnerRitualRing->SetMaterial(0, BasicShapeMaterial.Object);
		OuterRitualRing->SetMaterial(0, BasicShapeMaterial.Object);
		AltarCore->SetMaterial(0, BasicShapeMaterial.Object);
		PlatformBase->SetMaterial(0, BasicShapeMaterial.Object);
		PlatformTop->SetMaterial(0, BasicShapeMaterial.Object);
		PillarNorthWest->SetMaterial(0, BasicShapeMaterial.Object);
		PillarNorthEast->SetMaterial(0, BasicShapeMaterial.Object);
		PillarSouthWest->SetMaterial(0, BasicShapeMaterial.Object);
		PillarSouthEast->SetMaterial(0, BasicShapeMaterial.Object);
		FloorRing->SetMaterial(0, BasicShapeMaterial.Object);
		SummonBeam->SetMaterial(0, BasicShapeMaterial.Object);
		EnergyOrbA->SetMaterial(0, BasicShapeMaterial.Object);
		EnergyOrbB->SetMaterial(0, BasicShapeMaterial.Object);
		EnergyOrbC->SetMaterial(0, BasicShapeMaterial.Object);
	}

	ConstructorHelpers::FClassFinder<APawn> ShooterHeroClass(TEXT("/Game/Variant_Shooter/Blueprints/AI/BP_ShooterNPC.BP_ShooterNPC_C"));
	if (ShooterHeroClass.Succeeded())
	{
		SummonedCharacterClass = ShooterHeroClass.Class;
	}

}

void ASummoningAltar::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);

	if (!GetWorld())
	{
		return;
	}

	const float Time = GetWorld()->GetTimeSeconds();
	const float Pulse = (FMath::Sin(Time * 2.6f) + 1.0f) * 0.5f;
	const float FlashAlpha = FMath::Clamp(SummonFlashTimeRemaining / 0.55f, 0.0f, 1.0f);
	SummonFlashTimeRemaining = FMath::Max(0.0f, SummonFlashTimeRemaining - DeltaSeconds);

	RitualRing->SetRelativeRotation(FRotator(0.0f, Time * 22.0f, 0.0f));
	InnerRitualRing->SetRelativeRotation(FRotator(0.0f, -Time * 42.0f, 0.0f));
	OuterRitualRing->SetRelativeRotation(FRotator(0.0f, Time * 12.0f, 0.0f));
	OuterRitualRing->SetRelativeScale3D(FVector(5.2f + Pulse * 0.45f, 5.2f + Pulse * 0.45f, 0.018f));

	AltarCore->SetRelativeLocation(FVector(0.0f, 0.0f, 145.0f + FMath::Sin(Time * 1.9f) * 10.0f));
	AltarCore->AddLocalRotation(FRotator(0.0f, 55.0f * DeltaSeconds, 0.0f));
	SummonBeam->SetRelativeScale3D(FVector(0.13f + Pulse * 0.08f + FlashAlpha * 0.12f, 0.13f + Pulse * 0.08f + FlashAlpha * 0.12f, 3.0f + Pulse * 0.45f + FlashAlpha * 0.9f));

	const float Radius = 145.0f + Pulse * 22.0f;
	EnergyOrbA->SetRelativeLocation(FVector(FMath::Cos(Time * 1.6f) * Radius, FMath::Sin(Time * 1.6f) * Radius, 135.0f + Pulse * 20.0f));
	EnergyOrbB->SetRelativeLocation(FVector(FMath::Cos(Time * 1.6f + 2.094f) * Radius, FMath::Sin(Time * 1.6f + 2.094f) * Radius, 165.0f - Pulse * 15.0f));
	EnergyOrbC->SetRelativeLocation(FVector(FMath::Cos(Time * 1.6f + 4.188f) * Radius, FMath::Sin(Time * 1.6f + 4.188f) * Radius, 115.0f + Pulse * 12.0f));

	AltarGlow->SetIntensity(3600.0f + Pulse * 1800.0f + FlashAlpha * 7000.0f);
}

void ASummoningAltar::BeginPlay()
{
	Super::BeginPlay();
	ApplyAltarMaterials();
	UseRange->OnComponentBeginOverlap.AddDynamic(this, &ASummoningAltar::OnUseRangeOverlap);
	UseRange->OnComponentEndOverlap.AddDynamic(this, &ASummoningAltar::OnUseRangeEndOverlap);
	SetOfferMenuVisible(true);
	ShowDebugState(FText::FromString(TEXT("E to buy")));

	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		EnsureInteractionBinding(PlayerPawn);
	}

	SetInteractionPromptVisible(false);
}

void ASummoningAltar::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	ClosePanel();
	Super::EndPlay(EndPlayReason);
}

void ASummoningAltar::ApplyAltarMaterials()
{
	const FLinearColor AltarRed(1.0f, 0.0f, 0.0f, 1.0f);
	const FLinearColor StoneGray(0.18f, 0.18f, 0.20f, 1.0f);
	UStaticMeshComponent* VisualComponents[] = {
		RitualRing,
		InnerRitualRing,
		OuterRitualRing,
		AltarCore,
		SummonBeam,
		EnergyOrbA,
		EnergyOrbB,
		EnergyOrbC
	};

	UStaticMeshComponent* StoneComponents[] = {
		PlatformBase,
		PlatformTop,
		PillarNorthWest,
		PillarNorthEast,
		PillarSouthWest,
		PillarSouthEast,
		FloorRing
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

		Material->SetVectorParameterValue(TEXT("Color"), AltarRed);
		Material->SetVectorParameterValue(TEXT("BaseColor"), AltarRed);
		Material->SetVectorParameterValue(TEXT("EmissiveColor"), AltarRed);
		Material->SetScalarParameterValue(TEXT("EmissiveStrength"), 10.0f);
	}

	for (UStaticMeshComponent* StoneComponent : StoneComponents)
	{
		if (!StoneComponent)
		{
			continue;
		}

		UMaterialInstanceDynamic* Material = StoneComponent->CreateAndSetMaterialInstanceDynamic(0);
		if (!Material)
		{
			continue;
		}

		Material->SetVectorParameterValue(TEXT("Color"), StoneGray);
		Material->SetVectorParameterValue(TEXT("BaseColor"), StoneGray);
		Material->SetVectorParameterValue(TEXT("EmissiveColor"), FLinearColor(0.02f, 0.02f, 0.03f, 1.0f));
		Material->SetScalarParameterValue(TEXT("EmissiveStrength"), 0.25f);
	}
}

TArray<FAltarHeroOffer> ASummoningAltar::GetEffectiveOffers() const
{
	if (HeroOffers.Num() > 0)
	{
		return HeroOffers;
	}

	TArray<FAltarHeroOffer> Offers;

	if (SummonedCharacterClass)
	{
		FAltarHeroOffer DefaultOffer;
		DefaultOffer.DisplayName = FText::FromString(TEXT("Shooter NPC"));
		DefaultOffer.HeroClass = SummonedCharacterClass;
		DefaultOffer.RequiredResources = RequiredResources;
		Offers.Add(DefaultOffer);
	}

	return Offers;
}

bool ASummoningAltar::CanAffordOffer(const FAltarHeroOffer& Offer) const
{
	if (Offer.RequiredResources.Num() == 0)
	{
		return true;
	}

	if (const AActor* ResourceOwner = CurrentInteractor.Get())
	{
		if (const UResourceInventoryComponent* Inventory = ResourceOwner->FindComponentByClass<UResourceInventoryComponent>())
		{
			return Inventory->HasResources(Offer.RequiredResources);
		}
	}

	return false;
}

bool ASummoningAltar::TrySummon(AActor* ResourceOwner)
{
	if (!ResourceOwner)
	{
		BP_OnSummonFailed(ResourceOwner);
		return false;
	}

	const TArray<FAltarHeroOffer> Offers = GetEffectiveOffers();
	if (Offers.Num() == 0)
	{
		BP_OnSummonFailed(ResourceOwner);
		return false;
	}

	return TrySummonOffer(0, ResourceOwner);
}

bool ASummoningAltar::TrySummonOffer(int32 OfferIndex, AActor* ResourceOwner)
{
	const TArray<FAltarHeroOffer> Offers = GetEffectiveOffers();
	if (!ResourceOwner || !Offers.IsValidIndex(OfferIndex))
	{
		BP_OnSummonFailed(ResourceOwner);
		return false;
	}

	const FAltarHeroOffer& Offer = Offers[OfferIndex];
	if (!Offer.HeroClass)
	{
		BP_OnSummonFailed(ResourceOwner);
		return false;
	}

	bool bSummoned = false;
	UResourceInventoryComponent* Inventory = ResourceOwner->FindComponentByClass<UResourceInventoryComponent>();
	if (!Inventory || !Inventory->ConsumeResources(Offer.RequiredResources))
	{
		BP_OnSummonFailed(ResourceOwner);
	}
	else
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = ResourceOwner;
		SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

		APawn* SummonedPawn = GetWorld()->SpawnActor<APawn>(Offer.HeroClass, SummonPoint->GetComponentTransform(), SpawnParams);
		if (SummonedPawn)
		{
			SummonFlashTimeRemaining = 0.55f;
			BP_OnSummonSucceeded(SummonedPawn);
			bSummoned = true;
		}
		else
		{
			BP_OnSummonFailed(ResourceOwner);
		}
	}

	RefreshOfferText();

	return bSummoned;
}

void ASummoningAltar::EnsureInteractionBinding(APawn* InteractorPawn)
{
	if (!InteractorPawn)
	{
		return;
	}

	CurrentInteractor = InteractorPawn;
	CurrentInteractorController = Cast<APlayerController>(InteractorPawn->GetController());
	if (!CurrentInteractorController.IsValid())
	{
		return;
	}

	if (AgamerPlayerController* BaseController = Cast<AgamerPlayerController>(CurrentInteractorController.Get()))
	{
		BaseController->SetNearbyAltar(this);
	}

	if (AShooterPlayerController* ShooterController = Cast<AShooterPlayerController>(CurrentInteractorController.Get()))
	{
		ShooterController->SetNearbyAltar(this);
	}
}

void ASummoningAltar::SetInteractionPromptVisible(bool bVisible)
{
	if (InteractionPrompt)
	{
		InteractionPrompt->SetVisibility(bVisible);
	}
}

void ASummoningAltar::ShowDebugState(const FText& DebugText)
{
	if (OfferHintText)
	{
		OfferHintText->SetText(DebugText);
		OfferHintText->SetVisibility(true);
	}
}

void ASummoningAltar::HandleInteractPressed()
{
	if (!CurrentInteractor.IsValid())
	{
		return;
	}
	ConfirmSelectedOffer();
}

void ASummoningAltar::SetOfferMenuVisible(bool bVisible)
{
	bOfferSelectionVisible = bVisible;
	InteractionPrompt->SetVisibility(!bVisible && CurrentInteractor.IsValid());
	if (OfferTitleText)
	{
		OfferTitleText->SetVisibility(bVisible);
	}
	if (OfferListText)
	{
		OfferListText->SetVisibility(bVisible);
	}
	if (OfferHintText)
	{
		OfferHintText->SetVisibility(bVisible);
	}

	RefreshOfferText();
}

void ASummoningAltar::ClosePanel()
{
	bOfferSelectionVisible = false;
	if (OfferTitleText)
	{
		OfferTitleText->SetVisibility(false);
	}
	if (OfferListText)
	{
		OfferListText->SetVisibility(false);
	}
	if (OfferHintText)
	{
		OfferHintText->SetVisibility(false);
	}

	SetInteractionPromptVisible(CurrentInteractor.IsValid());
}

void ASummoningAltar::RefreshOfferText()
{
	if (!OfferTitleText || !OfferListText)
	{
		return;
	}

	const TArray<FAltarHeroOffer> Offers = GetEffectiveOffers();
	OfferTitleText->SetText(PanelTitle);

	FString ListText;
	if (Offers.Num() == 0)
	{
		ListText = TEXT("No heroes available");
	}
	else
	{
		SelectedOfferIndex = FMath::Clamp(SelectedOfferIndex, 0, Offers.Num() - 1);
		for (int32 Index = 0; Index < Offers.Num(); ++Index)
		{
			if (!ListText.IsEmpty())
			{
				ListText += TEXT("\n");
			}

			const bool bSelected = (Index == SelectedOfferIndex);
			ListText += bSelected ? TEXT("> ") : TEXT("  ");
			ListText += Offers[Index].DisplayName.IsEmpty() ? TEXT("Unnamed Hero") : Offers[Index].DisplayName.ToString();
			ListText += TEXT("  |  ");

			FString CostLabel;
			for (const FResourceCost& Cost : Offers[Index].RequiredResources)
			{
				if (Cost.Amount <= 0)
				{
					continue;
				}

				if (!CostLabel.IsEmpty())
				{
					CostLabel += TEXT("  ");
				}

				const UEnum* RarityEnum = StaticEnum<EResourceRarity>();
				const FString RarityName = RarityEnum
					? RarityEnum->GetDisplayNameTextByValue(static_cast<int64>(Cost.Rarity)).ToString()
					: TEXT("Resource");
				CostLabel += FString::Printf(TEXT("%s x%d"), *RarityName, Cost.Amount);
			}

			ListText += CostLabel.IsEmpty() ? TEXT("Free") : CostLabel;
		}
	}

	OfferListText->SetText(FText::FromString(ListText));
}

void ASummoningAltar::SelectPreviousOffer()
{
	if (!bOfferSelectionVisible)
	{
		return;
	}

	const int32 OfferCount = GetEffectiveOffers().Num();
	if (OfferCount <= 0)
	{
		return;
	}

	SelectedOfferIndex = (SelectedOfferIndex - 1 + OfferCount) % OfferCount;
	RefreshOfferText();
}

void ASummoningAltar::SelectNextOffer()
{
	if (!bOfferSelectionVisible)
	{
		return;
	}

	const int32 OfferCount = GetEffectiveOffers().Num();
	if (OfferCount <= 0)
	{
		return;
	}

	SelectedOfferIndex = (SelectedOfferIndex + 1) % OfferCount;
	RefreshOfferText();
}

void ASummoningAltar::ConfirmSelectedOffer()
{
	if (!bOfferSelectionVisible)
	{
		return;
	}

	if (TrySummonOffer(SelectedOfferIndex, CurrentInteractor.Get()))
	{
		ClosePanel();
	}
}

void ASummoningAltar::OnUseRangeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bAutoSummonOnOverlap)
	{
		TrySummon(OtherActor);
		return;
	}

	APawn* InteractorPawn = Cast<APawn>(OtherActor);
	if (!InteractorPawn || !InteractorPawn->IsPlayerControlled())
	{
		return;
	}

	EnsureInteractionBinding(InteractorPawn);
	SetOfferMenuVisible(true);
	ShowDebugState(FText::FromString(TEXT("In range")));
}

void ASummoningAltar::OnUseRangeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	// Keep the altar menu persistent in-world.
}
