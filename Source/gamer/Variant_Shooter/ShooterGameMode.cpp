// Copyright Epic Games, Inc. All Rights Reserved.


#include "Variant_Shooter/ShooterGameMode.h"
#include "Components/TextRenderComponent.h"
#include "Engine/World.h"
#include "GameFramework/PlayerStart.h"
#include "ResourceGame/ResourceMonsterCharacter.h"
#include "ResourceGame/ResourcePickup.h"
#include "ResourceGame/SummoningAltar.h"
#include "ShooterUI.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AShooterGameMode::AShooterGameMode()
{
	PrimaryActorTick.bCanEverTick = true;
}

void AShooterGameMode::BeginPlay()
{
	Super::BeginPlay();

	// create the UI
	ShooterUI = CreateWidget<UShooterUI>(UGameplayStatics::GetPlayerController(GetWorld(), 0), ShooterUIClass);
	if (ShooterUI)
	{
		ShooterUI->AddToViewport(0);
	}

	bBossStageActive = UGameplayStatics::HasOption(OptionsString, TEXT("BossStage"));
	if (bBossStageActive)
	{
		SetupBossStage();
	}
	else
	{
		InitializeResourceGate();
	}
}

void AShooterGameMode::Tick(float DeltaSeconds)
{
	Super::Tick(DeltaSeconds);
	UpdateBossHealthText();
}

void AShooterGameMode::IncrementTeamScore(uint8 TeamByte)
{
	// retrieve the team score if any
	int32 Score = 0;
	if (int32* FoundScore = TeamScores.Find(TeamByte))
	{
		Score = *FoundScore;
	}

	// increment the score for the given team
	++Score;
	TeamScores.Add(TeamByte, Score);

	// update the UI
	if (ShooterUI)
	{
		ShooterUI->BP_UpdateScore(TeamByte, Score);
	}
}

void AShooterGameMode::NotifyResourcePickupCollected(AResourcePickup* Pickup)
{
	if (!bStartBossStageAfterAllResources || bBossStageActive || bBossStageTravelStarted || !Pickup)
	{
		return;
	}

	RemainingResourcePickups.RemoveAll([Pickup](const TWeakObjectPtr<AResourcePickup>& TrackedPickup)
	{
		return !TrackedPickup.IsValid() || TrackedPickup.Get() == Pickup;
	});
	UE_LOG(LogTemp, Warning, TEXT("Resource collected. Remaining resources before boss stage: %d"), RemainingResourcePickups.Num());

	if (RemainingResourcePickups.Num() == 0)
	{
		StartBossStage();
	}
}

void AShooterGameMode::InitializeResourceGate()
{
	RemainingResourcePickups.Reset();

	if (!bStartBossStageAfterAllResources)
	{
		return;
	}

	TArray<AActor*> ResourceActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AResourcePickup::StaticClass(), ResourceActors);
	for (AActor* Actor : ResourceActors)
	{
		if (AResourcePickup* Pickup = Cast<AResourcePickup>(Actor))
		{
			RemainingResourcePickups.Add(Pickup);
		}
	}

	UE_LOG(LogTemp, Warning, TEXT("Resource gate initialized with %d resource pickups."), RemainingResourcePickups.Num());
}

void AShooterGameMode::StartBossStage()
{
	if (bBossStageTravelStarted || !GetWorld())
	{
		return;
	}

	bBossStageTravelStarted = true;
	bBossStageActive = true;

	UE_LOG(LogTemp, Warning, TEXT("All resources collected. Starting boss stage in the current level."));
	GetWorldTimerManager().SetTimerForNextTick(this, &AShooterGameMode::SetupBossStage);
}

void AShooterGameMode::SetupBossStage()
{
	TArray<AActor*> ResourceActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AResourcePickup::StaticClass(), ResourceActors);
	for (AActor* Actor : ResourceActors)
	{
		Actor->Destroy();
	}

	TArray<AActor*> AltarActors;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ASummoningAltar::StaticClass(), AltarActors);
	for (AActor* Actor : AltarActors)
	{
		Actor->Destroy();
	}

	TArray<AActor*> ExistingMonsters;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), AResourceMonsterCharacter::StaticClass(), ExistingMonsters);
	for (AActor* Actor : ExistingMonsters)
	{
		Actor->Destroy();
	}

	SpawnBoss();
}

bool AShooterGameMode::FindBossStageBaseTransform(FTransform& OutTransform) const
{
	if (!GetWorld())
	{
		return false;
	}

	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		OutTransform = PlayerPawn->GetActorTransform();
		return true;
	}

	TArray<AActor*> PlayerStarts;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), PlayerStarts);
	if (PlayerStarts.Num() > 0)
	{
		OutTransform = PlayerStarts[0]->GetActorTransform();
		OutTransform.AddToTranslation(FVector::UpVector * 120.0f);
		return true;
	}

	UE_LOG(LogTemp, Warning, TEXT("Boss stage could not find PlayerStart."));
	return false;
}

void AShooterGameMode::SpawnBoss()
{
	UClass* ResolvedBossClass = BossMonsterClass.Get();
	if (!ResolvedBossClass)
	{
		ResolvedBossClass = StaticLoadClass(AResourceMonsterCharacter::StaticClass(), nullptr, TEXT("/Game/myproject/BP_Monster_Brute.BP_Monster_Brute_C"));
	}

	if (!ResolvedBossClass)
	{
		UE_LOG(LogTemp, Error, TEXT("Could not spawn boss because no boss class is configured or loadable."));
		return;
	}

	FTransform SpawnTransform;
	if (FindBossStageBaseTransform(SpawnTransform))
	{
		SpawnTransform.AddToTranslation(SpawnTransform.GetRotation().GetForwardVector() * BossSpawnOffset.X);
		SpawnTransform.AddToTranslation(SpawnTransform.GetRotation().GetRightVector() * BossSpawnOffset.Y);
		SpawnTransform.AddToTranslation(FVector::UpVector * BossSpawnOffset.Z);
	}
	else if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		SpawnTransform = PlayerPawn->GetActorTransform();
		SpawnTransform.AddToTranslation(PlayerPawn->GetActorForwardVector() * BossSpawnOffset.X);
		SpawnTransform.AddToTranslation(PlayerPawn->GetActorRightVector() * BossSpawnOffset.Y);
		SpawnTransform.AddToTranslation(FVector::UpVector * BossSpawnOffset.Z);
	}
	else
	{
		SpawnTransform = FTransform(FRotator::ZeroRotator, FVector(1200.0f, 0.0f, 120.0f));
	}

	SpawnTransform.SetScale3D(FVector(BossScale));

	FActorSpawnParameters SpawnParams;
	SpawnParams.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AdjustIfPossibleButAlwaysSpawn;

	AResourceMonsterCharacter* Boss = GetWorld()->SpawnActor<AResourceMonsterCharacter>(ResolvedBossClass, SpawnTransform, SpawnParams);
	if (!Boss)
	{
		UE_LOG(LogTemp, Error, TEXT("SpawnActor failed for boss class %s."), *GetNameSafe(ResolvedBossClass));
		return;
	}

	Boss->ConfigureMonster(EResourceRarity::Legendary, EResourceMonsterType::Brute);
	ActiveBoss = Boss;
	AttachBossHealthText(Boss);
#if WITH_EDITOR
	Boss->SetActorLabel(TEXT("Boss_Legendary_Brute"));
#endif
	UE_LOG(LogTemp, Warning, TEXT("Boss stage started. Spawned %s."), *GetNameSafe(Boss));
}

void AShooterGameMode::AttachBossHealthText(AResourceMonsterCharacter* Boss)
{
	if (!Boss)
	{
		return;
	}

	BossHealthText = NewObject<UTextRenderComponent>(Boss, TEXT("Boss Health Text"));
	if (!BossHealthText)
	{
		return;
	}

	BossHealthText->SetupAttachment(Boss->GetRootComponent());
	BossHealthText->SetRelativeLocation(FVector(0.0f, 0.0f, 260.0f));
	BossHealthText->SetHorizontalAlignment(EHorizTextAligment::EHTA_Center);
	BossHealthText->SetVerticalAlignment(EVerticalTextAligment::EVRTA_TextCenter);
	BossHealthText->SetWorldSize(42.0f);
	BossHealthText->SetTextRenderColor(FColor::Red);
	BossHealthText->SetCollisionEnabled(ECollisionEnabled::NoCollision);
	BossHealthText->RegisterComponent();
	UpdateBossHealthText();
}

void AShooterGameMode::UpdateBossHealthText()
{
	AResourceMonsterCharacter* Boss = ActiveBoss.Get();
	if (!Boss || !IsValid(Boss) || !BossHealthText)
	{
		return;
	}

	const int32 HealthPercent = FMath::RoundToInt(Boss->GetHealthPercent() * 100.0f);
	BossHealthText->SetText(FText::FromString(FString::Printf(TEXT("BOSS HP: %d%%"), HealthPercent)));

	if (APawn* PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0))
	{
		const FVector ToPlayer = PlayerPawn->GetActorLocation() - BossHealthText->GetComponentLocation();
		if (!ToPlayer.IsNearlyZero())
		{
			BossHealthText->SetWorldRotation(ToPlayer.Rotation());
		}
	}
}
