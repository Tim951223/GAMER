// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "ResourceTypes.h"
#include "ResourceMonsterCharacter.generated.h"

class USphereComponent;
class UPointLightComponent;
class UStaticMeshComponent;

UENUM(BlueprintType)
enum class EResourceMonsterType : uint8
{
	Grunt UMETA(DisplayName = "Grunt"),
	Fast UMETA(DisplayName = "Fast"),
	Brute UMETA(DisplayName = "Brute"),
	Ranged UMETA(DisplayName = "Ranged")
};

UCLASS(Blueprintable)
class GAMER_API AResourceMonsterCharacter : public ACharacter
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* AttackRange;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Type", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TypeCore;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Type", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TypeMarkerA;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Type", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TypeMarkerB;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Type", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TypeMarkerC;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Type", meta = (AllowPrivateAccess = "true"))
	UPointLightComponent* TypeGlow;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster")
	EResourceRarity StrengthTier = EResourceRarity::Common;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster")
	EResourceMonsterType MonsterType = EResourceMonsterType::Grunt;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster", meta = (ClampMin = 1))
	float BaseHealth = 100.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster", meta = (ClampMin = 0))
	float BaseDamage = 10.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster", meta = (ClampMin = 0))
	float ChaseSpeed = 350.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster", meta = (ClampMin = 0))
	float AttackCooldown = 1.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster|Detection", meta = (ClampMin = 0, Units = "cm"))
	float AggroRadius = 650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster|Detection", meta = (ClampMin = 0, Units = "cm"))
	float LoseInterestRadius = 1000.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster|Detection", meta = (ClampMin = 0, Units = "cm"))
	float PreferredRangedDistance = 650.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster|Debug")
	bool bDrawAggroDebug = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster|UI")
	bool bShowHealthBar = true;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster|UI", meta = (ClampMin = 0, Units = "cm"))
	float HealthBarHeight = 150.0f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Monster|UI", meta = (ClampMin = 1, Units = "cm"))
	float HealthBarWidth = 90.0f;

	float MaxHealth = 0.0f;
	float CurrentHealth = 0.0f;
	float LastAttackTime = -1000.0f;
	bool bIsAggro = false;

public:
	AResourceMonsterCharacter();

	UFUNCTION(BlueprintCallable, Category = "Monster")
	void ConfigureFromRarity(EResourceRarity Rarity);

	UFUNCTION(BlueprintCallable, Category = "Monster")
	void ConfigureMonster(EResourceRarity Rarity, EResourceMonsterType Type);

	UFUNCTION(BlueprintPure, Category = "Monster|Health")
	float GetHealthPercent() const;

	virtual void Tick(float DeltaSeconds) override;
	virtual float TakeDamage(float Damage, struct FDamageEvent const& DamageEvent, AController* EventInstigator, AActor* DamageCauser) override;

protected:
	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void BeginPlay() override;

	float GetRarityMultiplier() const;
	float GetTypeHealthMultiplier() const;
	float GetTypeDamageMultiplier() const;
	float GetTypeSpeedMultiplier() const;
	float GetScaledDamage() const;
	float GetAttackRange() const;
	float GetEffectiveAggroRadius() const;
	float GetEffectiveLoseInterestRadius() const;
	FLinearColor GetTypeColor() const;
	void ApplyTypeVisuals();
	void ApplyTypeMaterial();
	void DrawWorldHealthBar(APawn* PlayerPawn) const;
	void UpdateAggroState(float DistanceSquared);
	bool CanAttack(float DistanceSquared) const;
};
