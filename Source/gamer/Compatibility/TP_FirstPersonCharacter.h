// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "ShooterCharacter.h"
#include "TP_FirstPersonCharacter.generated.h"

/**
 * Compatibility class for template assets that still reference
 * /Script/TP_FirstPerson.TP_FirstPersonCharacter.
 */
UCLASS(Blueprintable, BlueprintType)
class GAMER_API ATP_FirstPersonCharacter : public AShooterCharacter
{
	GENERATED_BODY()
};
