// Copyright Epic Games, Inc. All Rights Reserved.


#include "gamerPlayerController.h"
#include "EnhancedInputSubsystems.h"
#include "Engine/LocalPlayer.h"
#include "InputMappingContext.h"
#include "InputCoreTypes.h"
#include "ResourceGame/SummoningAltar.h"
#include "gamerCameraManager.h"
#include "Blueprint/UserWidget.h"
#include "gamer.h"
#include "Widgets/Input/SVirtualJoystick.h"

AgamerPlayerController::AgamerPlayerController()
{
	// set the player camera manager class
	PlayerCameraManagerClass = AgamerCameraManager::StaticClass();
}

void AgamerPlayerController::BeginPlay()
{
	Super::BeginPlay();

	
	// only spawn touch controls on local player controllers
	if (ShouldUseTouchControls() && IsLocalPlayerController())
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
}

void AgamerPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	// only add IMCs for local player controllers
	if (IsLocalPlayerController())
	{
		InputComponent->BindKey(EKeys::E, IE_Pressed, this, &AgamerPlayerController::HandleInteractPressed);
		InputComponent->BindKey(EKeys::Up, IE_Pressed, this, &AgamerPlayerController::HandleAltarSelectionUp);
		InputComponent->BindKey(EKeys::Down, IE_Pressed, this, &AgamerPlayerController::HandleAltarSelectionDown);
		InputComponent->BindKey(EKeys::Enter, IE_Pressed, this, &AgamerPlayerController::HandleAltarSelectionConfirm);

		// Add Input Mapping Context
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

bool AgamerPlayerController::ShouldUseTouchControls() const
{
	// are we on a mobile platform? Should we force touch?
	return SVirtualJoystick::ShouldDisplayTouchInterface() || bForceTouchControls;
}

void AgamerPlayerController::SetNearbyAltar(ASummoningAltar* InAltar)
{
	NearbyAltar = InAltar;
}

void AgamerPlayerController::ClearNearbyAltar(ASummoningAltar* InAltar)
{
	if (NearbyAltar.Get() == InAltar)
	{
		NearbyAltar.Reset();
	}
}

void AgamerPlayerController::HandleInteractPressed()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->HandleInteractPressed();
	}
}

void AgamerPlayerController::HandleAltarSelectionUp()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->SelectPreviousOffer();
	}
}

void AgamerPlayerController::HandleAltarSelectionDown()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->SelectNextOffer();
	}
}

void AgamerPlayerController::HandleAltarSelectionConfirm()
{
	if (ASummoningAltar* Altar = NearbyAltar.Get())
	{
		Altar->ConfirmSelectedOffer();
	}
}
