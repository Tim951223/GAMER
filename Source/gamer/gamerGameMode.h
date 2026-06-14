// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "gamerGameMode.generated.h"

/**
 *  Simple GameMode for a first person game
 */
UCLASS(abstract)
class AgamerGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AgamerGameMode();

protected:
	virtual void BeginPlay() override;
};



