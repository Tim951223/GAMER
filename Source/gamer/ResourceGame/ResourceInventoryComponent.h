// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "ResourceTypes.h"
#include "ResourceInventoryComponent.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FResourceChangedDelegate, EResourceRarity, Rarity, int32, NewAmount);

UCLASS(ClassGroup = (ResourceGame), BlueprintType, Blueprintable, meta = (BlueprintSpawnableComponent))
class GAMER_API UResourceInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UPROPERTY(BlueprintAssignable, Category = "Resources")
	FResourceChangedDelegate OnResourceChanged;

private:
	UPROPERTY(VisibleAnywhere, Category = "Resources")
	TMap<EResourceRarity, int32> ResourceCounts;

public:
	UResourceInventoryComponent();

	UFUNCTION(BlueprintCallable, Category = "Resources")
	void AddResource(EResourceRarity Rarity, int32 Amount);

	UFUNCTION(BlueprintPure, Category = "Resources")
	int32 GetResourceAmount(EResourceRarity Rarity) const;

	UFUNCTION(BlueprintCallable, Category = "Resources")
	bool HasResources(const TArray<FResourceCost>& Costs) const;

	UFUNCTION(BlueprintCallable, Category = "Resources")
	bool ConsumeResources(const TArray<FResourceCost>& Costs);
};
