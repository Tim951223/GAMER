// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "gamerPlayerController.generated.h"

class UInputMappingContext;
class UUserWidget;
class ASummoningAltar;

/**
 *  Simple first person Player Controller
 *  Manages the input mapping context.
 *  Overrides the Player Camera Manager class.
 */
UCLASS(abstract, config="Game")
class GAMER_API AgamerPlayerController : public APlayerController
{
	GENERATED_BODY()
	
public:

	/** Constructor */
	AgamerPlayerController();

	/** Sets the altar that can currently receive interaction input */
	void SetNearbyAltar(ASummoningAltar* InAltar);

	/** Clears the currently tracked altar if it matches */
	void ClearNearbyAltar(ASummoningAltar* InAltar);

	/** Routes the interact key to the nearby altar */
	void HandleInteractPressed();
	void HandleAltarSelectionUp();
	void HandleAltarSelectionDown();
	void HandleAltarSelectionConfirm();

protected:

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> DefaultMappingContexts;

	/** Input Mapping Contexts */
	UPROPERTY(EditAnywhere, Category="Input|Input Mappings")
	TArray<UInputMappingContext*> MobileExcludedMappingContexts;

	/** Mobile controls widget to spawn */
	UPROPERTY(EditAnywhere, Category="Input|Touch Controls")
	TSubclassOf<UUserWidget> MobileControlsWidgetClass;

	/** Pointer to the mobile controls widget */
	UPROPERTY()
	TObjectPtr<UUserWidget> MobileControlsWidget;

	/** If true, the player will use UMG touch controls even if not playing on mobile platforms */
	UPROPERTY(EditAnywhere, Config, Category = "Input|Touch Controls")
	bool bForceTouchControls = false;

	/** Gameplay initialization */
	virtual void BeginPlay() override;

	/** Input mapping context setup */
	virtual void SetupInputComponent() override;

	/** Returns true if the player should use UMG touch controls */
	bool ShouldUseTouchControls() const;

private:
	UPROPERTY()
	TWeakObjectPtr<ASummoningAltar> NearbyAltar;
};
