// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ResourceMonsterCharacter.h"
#include "ResourceTypes.h"
#include "TimerManager.h"
#include "ResourcePickup.generated.h"

class UResourceInventoryComponent;
class UPointLightComponent;
class USceneComponent;
class USphereComponent;
class UStaticMeshComponent;

UCLASS(Blueprintable)
class GAMER_API AResourcePickup : public AActor
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* SceneRoot;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* CollectionRange;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* ResourceCore;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* GroundMarker;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* OfferingPedestal;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* OfferingPlate;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SecondaryMarker;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TertiaryMarker;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* LightPillar;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* ResourceShardA;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* ResourceShardB;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* ResourceShardC;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* OrbitRing;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* PulseRing;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SparkA;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SparkB;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SparkC;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UPointLightComponent* ResourceGlow;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource")
	EResourceRarity Rarity = EResourceRarity::Common;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource", meta = (ClampMin = 1))
	int32 Amount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource|Respawn")
	bool bRespawnAfterCollection = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Resource|Respawn", meta = (ClampMin = 0, Units = "s"))
	float RespawnDelay = 60.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guards")
	TSubclassOf<AResourceMonsterCharacter> MonsterClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guards")
	bool bRandomizeMonsterTypes = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guards", meta = (ClampMin = 0))
	int32 BaseMonsterCount = 1;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guards", meta = (ClampMin = 0))
	float SpawnRadius = 700.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Guards")
	bool bSpawnGuardsOnBeginPlay = true;

	bool bIsAvailable = true;
	FTimerHandle RespawnTimerHandle;

public:
	AResourcePickup();

	virtual void Tick(float DeltaSeconds) override;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	UFUNCTION()
	void OnCollectionOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

#if WITH_EDITOR
	virtual void PostEditChangeProperty(FPropertyChangedEvent& PropertyChangedEvent) override;
#endif

	int32 GetRarityRank() const;
	FLinearColor GetRarityColor() const;
	void ApplyResourceMaterial();
	void UpdateVisualsForRarity();
	void SetResourceVisualsEnabled(bool bEnabled);
	bool TryCollectFromActor(AActor* OtherActor);
	EResourceMonsterType PickMonsterType() const;
	TSubclassOf<AResourceMonsterCharacter> ResolveMonsterClass(EResourceMonsterType Type) const;
	void SetAvailable(bool bNewAvailable);
	void RespawnResource();
	void SpawnGuardMonsters();
};
