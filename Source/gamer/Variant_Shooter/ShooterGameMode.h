// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ShooterGameMode.generated.h"

class AResourceMonsterCharacter;
class AResourcePickup;
class UTextRenderComponent;
class UShooterUI;

/**
 *  Simple GameMode for a first person shooter game
 *  Manages game UI
 *  Keeps track of team scores
 */
UCLASS(abstract)
class GAMER_API AShooterGameMode : public AGameModeBase
{
	GENERATED_BODY()
	
protected:

	/** Type of UI widget to spawn */
	UPROPERTY(EditAnywhere, Category="Shooter")
	TSubclassOf<UShooterUI> ShooterUIClass;

	/** Pointer to the UI widget */
	TObjectPtr<UShooterUI> ShooterUI;

	/** Map of scores by team ID */
	TMap<uint8, int32> TeamScores;

	/** If true, collecting every placed resource pickup starts the boss stage. */
	UPROPERTY(EditAnywhere, Category="Resource Game")
	bool bStartBossStageAfterAllResources = true;

	/** URL option used to mark the reloaded map as the boss stage. */
	UPROPERTY(EditAnywhere, Category="Resource Game")
	FString BossStageOption = TEXT("BossStage=1");

	/** Boss class to spawn in the boss stage. Falls back to BP_Monster_Brute if unset. */
	UPROPERTY(EditAnywhere, Category="Resource Game|Boss")
	TSubclassOf<AResourceMonsterCharacter> BossMonsterClass;

	/** Spawn offset from the player start used for the boss stage. */
	UPROPERTY(EditAnywhere, Category="Resource Game|Boss")
	FVector BossSpawnOffset = FVector(1200.0f, 0.0f, 120.0f);

	/** Actor scale applied to the spawned boss. */
	UPROPERTY(EditAnywhere, Category="Resource Game|Boss", meta=(ClampMin=0.1))
	float BossScale = 2.25f;

	TArray<TWeakObjectPtr<AResourcePickup>> RemainingResourcePickups;
	bool bBossStageActive = false;
	bool bBossStageTravelStarted = false;

	TWeakObjectPtr<AResourceMonsterCharacter> ActiveBoss;
	TObjectPtr<UTextRenderComponent> BossHealthText;

protected:

	AShooterGameMode();

	/** Gameplay initialization */
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaSeconds) override;

public:

	/** Increases the score for the given team */
	void IncrementTeamScore(uint8 TeamByte);

	/** Called by resource pickups when the player collects them. */
	void NotifyResourcePickupCollected(AResourcePickup* Pickup);

protected:
	void InitializeResourceGate();
	void StartBossStage();
	void SetupBossStage();
	bool FindBossStageBaseTransform(FTransform& OutTransform) const;
	void SpawnBoss();
	void AttachBossHealthText(AResourceMonsterCharacter* Boss);
	void UpdateBossHealthText();
};
