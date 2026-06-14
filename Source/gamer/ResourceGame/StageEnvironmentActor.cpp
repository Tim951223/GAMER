// Copyright Epic Games, Inc. All Rights Reserved.

#include "StageEnvironmentActor.h"

#include "Components/DirectionalLightComponent.h"
#include "Components/SceneComponent.h"
#include "Components/PointLightComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Components/SkyLightComponent.h"
#include "Components/ExponentialHeightFogComponent.h"
#include "Engine/StaticMesh.h"
#include "Materials/MaterialInstanceDynamic.h"
#include "Materials/MaterialInterface.h"
#include "UObject/ConstructorHelpers.h"

AStageEnvironmentActor::AStageEnvironmentActor()
{
	PrimaryActorTick.bCanEverTick = false;

	USceneComponent* Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	Ground = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ground"));
	Ground->SetupAttachment(RootComponent);
	Ground->SetRelativeScale3D(FVector(18.0f, 18.0f, 0.10f));
	Ground->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	Ground->SetCastShadow(false);

	FarBackWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Far Back Wall"));
	FarBackWall->SetupAttachment(RootComponent);
	FarBackWall->SetRelativeLocation(FVector(-1900.0f, 0.0f, 450.0f));
	FarBackWall->SetRelativeScale3D(FVector(0.15f, 22.0f, 9.0f));
	FarBackWall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	FarBackWall->SetCastShadow(false);

	LeftWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Left Wall"));
	LeftWall->SetupAttachment(RootComponent);
	LeftWall->SetRelativeLocation(FVector(0.0f, -1900.0f, 450.0f));
	LeftWall->SetRelativeScale3D(FVector(22.0f, 0.15f, 9.0f));
	LeftWall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	LeftWall->SetCastShadow(false);

	RightWall = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Right Wall"));
	RightWall->SetupAttachment(RootComponent);
	RightWall->SetRelativeLocation(FVector(0.0f, 1900.0f, 450.0f));
	RightWall->SetRelativeScale3D(FVector(22.0f, 0.15f, 9.0f));
	RightWall->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	RightWall->SetCastShadow(false);

	CeilingRing = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Ceiling Ring"));
	CeilingRing->SetupAttachment(RootComponent);
	CeilingRing->SetRelativeLocation(FVector(0.0f, 0.0f, 980.0f));
	CeilingRing->SetRelativeScale3D(FVector(20.0f, 20.0f, 0.05f));
	CeilingRing->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	CeilingRing->SetCastShadow(false);

	SunLight = CreateDefaultSubobject<UDirectionalLightComponent>(TEXT("Sun Light"));
	SunLight->SetupAttachment(RootComponent);
	SunLight->SetRelativeRotation(FRotator(-35.0f, -25.0f, 0.0f));
	SunLight->SetIntensity(3.5f);
	SunLight->SetLightColor(FColor(255, 230, 209));

	SkyLight = CreateDefaultSubobject<USkyLightComponent>(TEXT("Sky Light"));
	SkyLight->SetupAttachment(RootComponent);
	SkyLight->SetIntensity(0.8f);

	Fog = CreateDefaultSubobject<UExponentialHeightFogComponent>(TEXT("Fog"));
	Fog->SetupAttachment(RootComponent);
	Fog->FogDensity = 0.013f;
	Fog->FogHeightFalloff = 0.22f;
	Fog->SetFogInscatteringColor(FLinearColor(0.10f, 0.10f, 0.12f));
	Fog->SetDirectionalInscatteringColor(FLinearColor(0.20f, 0.16f, 0.14f));
	Fog->SetVolumetricFog(true);

	AmbientRingLight = CreateDefaultSubobject<UPointLightComponent>(TEXT("Ambient Ring Light"));
	AmbientRingLight->SetupAttachment(RootComponent);
	AmbientRingLight->SetRelativeLocation(FVector(0.0f, 0.0f, 320.0f));
	AmbientRingLight->SetIntensity(2500.0f);
	AmbientRingLight->SetAttenuationRadius(2400.0f);
	AmbientRingLight->SetLightColor(FLinearColor(0.35f, 0.12f, 0.08f));
	AmbientRingLight->bUseInverseSquaredFalloff = false;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> CubeMesh(TEXT("/Engine/BasicShapes/Cube.Cube"));
	static ConstructorHelpers::FObjectFinder<UMaterialInterface> BasicShapeMaterial(TEXT("/Engine/BasicShapes/BasicShapeMaterial.BasicShapeMaterial"));

	if (CubeMesh.Succeeded())
	{
		Ground->SetStaticMesh(CubeMesh.Object);
		FarBackWall->SetStaticMesh(CubeMesh.Object);
		LeftWall->SetStaticMesh(CubeMesh.Object);
		RightWall->SetStaticMesh(CubeMesh.Object);
		CeilingRing->SetStaticMesh(CubeMesh.Object);
	}

	if (BasicShapeMaterial.Succeeded())
	{
		Ground->SetMaterial(0, BasicShapeMaterial.Object);
		FarBackWall->SetMaterial(0, BasicShapeMaterial.Object);
		LeftWall->SetMaterial(0, BasicShapeMaterial.Object);
		RightWall->SetMaterial(0, BasicShapeMaterial.Object);
		CeilingRing->SetMaterial(0, BasicShapeMaterial.Object);
	}

	ConfigureMaterial(Ground, FLinearColor(0.12f, 0.12f, 0.14f, 1.0f), 0.10f);
	ConfigureMaterial(FarBackWall, FLinearColor(0.08f, 0.08f, 0.10f, 1.0f), 0.05f);
	ConfigureMaterial(LeftWall, FLinearColor(0.09f, 0.09f, 0.11f, 1.0f), 0.05f);
	ConfigureMaterial(RightWall, FLinearColor(0.09f, 0.09f, 0.11f, 1.0f), 0.05f);
	ConfigureMaterial(CeilingRing, FLinearColor(0.05f, 0.05f, 0.07f, 1.0f), 0.02f);
}

void AStageEnvironmentActor::ConfigureMaterial(UStaticMeshComponent* MeshComponent, const FLinearColor& BaseColor, float EmissiveStrength)
{
	if (!MeshComponent)
	{
		return;
	}

	UMaterialInstanceDynamic* Material = MeshComponent->CreateAndSetMaterialInstanceDynamic(0);
	if (!Material)
	{
		return;
	}

	Material->SetVectorParameterValue(TEXT("Color"), BaseColor);
	Material->SetVectorParameterValue(TEXT("BaseColor"), BaseColor);
	Material->SetVectorParameterValue(TEXT("EmissiveColor"), BaseColor * EmissiveStrength);
	Material->SetScalarParameterValue(TEXT("EmissiveStrength"), EmissiveStrength);
}
