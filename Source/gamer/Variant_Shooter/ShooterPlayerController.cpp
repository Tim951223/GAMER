// Copyright Epic Games, Inc. All Rights Reserved.


#include "Variant_Shooter/ShooterPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/PlayerStart.h"
#include "InputCoreTypes.h"
#include "ResourceInventoryComponent.h"
#include "ResourceInventoryWidget.h"
#include "ResourceGame/SummoningAltar.h"
#include "ShooterCharacter.h"
#include "ShooterBulletCounterUI.h"
#include "gamer.h"
#include "Widgets/Input/SVirtualJoystick.h"

void AShooterPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// only spawn touch controls on local player controllers
	if (IsLocalPlayerController())
	{
		if (ShouldUseTouchControls())
		{
			// spawn the mobile controls widget
			MobileControlsWidget = CreateWidget<UUserWidget>(this, MobileControlsWidgetClass);

			if (MobileControlsWidget)
			{
				// add the controls to the player screen
				MobileControlsWidget->AddToPlayerScreen(0);

			} else {

				UE_LOG(Loggamer, Error, TEXT("Could not spawn mobile controls widget."));

			}
		}

		// create the bullet counter widget and add it to the screen
		if (!BulletCounterUIClass)
		{
			BulletCounterUIClass = UShooterBulletCounterUI::StaticClass();
		}

		BulletCounterUI = CreateWidget<UShooterBulletCounterUI>(this, BulletCounterUIClass);

		if (BulletCounterUI)
		{
			BulletCounterUI->AddToPlayerScreen(0);

		} else {

			UE_LOG(Loggamer, Error, TEXT("Could not spawn bullet counter widget."));

		}

		if (!ResourceHUDClass)
		{
			ResourceHUDClass = UResourceInventoryWidget::StaticClass();
		}

		ResourceHUD = CreateWidget<UResourceInventoryWidget>(this, ResourceHUDClass);
		if (ResourceHUD)
		{
			ResourceHUD->AddToPlayerScreen(0);
			for (int32 RarityIndex = 0; RarityIndex <= static_cast<int32>(EResourceRarity::Legendary); ++RarityIndex)
			{
				ResourceHUD->SetResourceAmount(static_cast<EResourceRarity>(RarityIndex), 0);
			}
		}
		else
		{
			UE_LOG(Loggamer, Error, TEXT("Could not spawn resource HUD widget."));
		}
		
	}
}

void AShooterPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AShooterPlayerController::HandleInteractPressed);
		InputComponent->BindKey(EKeys::Up, IE_Pressed, this, &AShooterPlayerController::HandleAltarSelectionUp);
		InputComponent->BindKey(EKeys::Down, IE_Pressed, this, &AShooterPlayerController::HandleAltarSelectionDown);
		InputComponent->BindKey(EKeys::Enter, IE_Pressed, this, &AShooterPlayerController::HandleAltarSelectionConfirm);

		// add the input mapping contexts
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem = ULocalPlayer::GetSubsystem<UEnhancedInputLocalPlayerSubsystem>(GetLocalPlayer()))
		{
			for (UInputMappingContext* CurrentContext : DefaultMappingContexts)
			{
				Subsystem->AddMappingContext(CurrentContext, 0);
			}

			// only add these IMCs if we're not using mobile touch input
			if (!ShouldUseTouchControls())
			{
				for (UInputMappingContext* CurrentContext : MobileExcludedMappingContexts)
				{
					Subsystem->AddMappingContext(CurrentContext, 0);
				}
			}
		}
	}
}

void AShooterPlayerController::OnPossess(APawn* InPawn)
{
	Super::OnPossess(InPawn);

	// subscribe to the pawn's OnDestroyed delegate
	InPawn->OnDestroyed.AddDynamic(this, &AShooterPlayerController::OnPawnDestroyed);

	// is this a shooter character?
	if (AShooterCharacter* ShooterCharacter = Cast<AShooterCharacter>(InPawn))
	{
		// add the player tag
		ShooterCharacter->Tags.Add(PlayerPawnTag);

		// subscribe to the pawn's delegates
		ShooterCharacter->OnBulletCountUpdated.AddDynamic(this, &AShooterPlayerController::OnBulletCountUpdated);
		ShooterCharacter->OnDamaged.AddDynamic(this, &AShooterPlayerController::OnPawnDamaged);

		if (TrackedResourceInventory)
		{
			TrackedResourceInventory->OnResourceChanged.RemoveDynamic(this, &AShooterPlayerController::OnResourceChanged);
		}

		TrackedResourceInventory = ShooterCharacter->GetResourceInventoryComponent();
		if (TrackedResourceInventory)
		{
			TrackedResourceInventory->OnResourceChanged.AddDynamic(this, &AShooterPlayerController::OnResourceChanged);
			for (int32 RarityIndex = 0; RarityIndex <= static_cast<int32>(EResourceRarity::Legendary); ++RarityIndex)
			{
				const EResourceRarity Rarity = static_cast<EResourceRarity>(RarityIndex);
				OnResourceChanged(Rarity, TrackedResourceInventory->GetResourceAmount(Rarity));
			}
		}

		// force update the life bar
		ShooterCharacter->OnDamaged.Broadcast(1.0f);
	}
}

void AShooterPlayerController::OnPawnDestroyed(AActor* DestroyedActor)
{
	// reset the bullet counter HUD
	if (IsValid(BulletCounterUI))
	{
		BulletCounterUI->BP_UpdateBulletCounter(0, 0);
	}

	// find the player start
	TArray<AActor*> ActorList;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), APlayerStart::StaticClass(), ActorList);

	if (ActorList.Num() > 0)
	{
		// select a random player start
		AActor* RandomPlayerStart = ActorList[FMath::RandRange(0, ActorList.Num() - 1)];

		// spawn a character at the player start
		const FTransform SpawnTransform = RandomPlayerStart->GetActorTransform();

		if (AShooterCharacter* RespawnedCharacter = GetWorld()->SpawnActor<AShooterCharacter>(CharacterClass, SpawnTransform))
		{
			// possess the character
			Possess(RespawnedCharacter);
		}
	}
}

void AShooterPlayerController::OnBulletCountUpdated(int32 MagazineSize, int32 Bullets)
{
	// update the UI
	if (BulletCounterUI)
	{
		BulletCounterUI->BP_UpdateBulletCounter(MagazineSize, Bullets);
	}
}

void AShooterPlayerController::OnPawnDamaged(float LifePercent)
{
	if (IsValid(BulletCounterUI))
	{
		BulletCounterUI->BP_Damaged(LifePercent);
	}
}

void AShooterPlayerController::SetNearbyAltar(ASummoningAltar* InAltar)
{
	NearbyAltar = InAltar;
}

void AShooterPlayerController::ClearNearbyAltar(ASummoningAltar* InAltar)
{
	if (NearbyAltar.Get() == InAltar)
	{
		NearbyAltar.Reset();
	}
}

void AShooterPlayerController::OnResourceChanged(EResourceRarity Rarity, int32 NewAmount)
{
	if (IsValid(ResourceHUD))
	{
		ResourceHUD->SetResourceAmount(Rarity, NewAmount);
	}
}

void AShooterPlayerController::HandleInteractPressed()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->HandleInteractPressed();
	}
}

void AShooterPlayerController::HandleAltarSelectionUp()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->SelectPreviousOffer();
	}
}

void AShooterPlayerController::HandleAltarSelectionDown()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->SelectNextOffer();
	}
}

void AShooterPlayerController::HandleAltarSelectionConfirm()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->ConfirmSelectedOffer();
	}
}

bool AShooterPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}
