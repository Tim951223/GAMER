// Copyright Epic Games, Inc. All Rights Reserved.

#include "ResourceInventoryComponent.h"

UResourceInventoryComponent::UResourceInventoryComponent()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UResourceInventoryComponent::AddResource(EResourceRarity Rarity, int32 Amount)
{
	if (Amount <= 0)
	{
		return;
	}

	const int32 NewAmount = GetResourceAmount(Rarity) + Amount;
	ResourceCounts.Add(Rarity, NewAmount);
	OnResourceChanged.Broadcast(Rarity, NewAmount);
}

int32 UResourceInventoryComponent::GetResourceAmount(EResourceRarity Rarity) const
{
	if (const int32* FoundAmount = ResourceCounts.Find(Rarity))
	{
		return *FoundAmount;
	}

	return 0;
}

bool UResourceInventoryComponent::HasResources(const TArray<FResourceCost>& Costs) const
{
	for (const FResourceCost& Cost : Costs)
	{
		if (Cost.Amount > 0 && GetResourceAmount(Cost.Rarity) < Cost.Amount)
		{
			return false;
		}
	}

	return true;
}

bool UResourceInventoryComponent::ConsumeResources(const TArray<FResourceCost>& Costs)
{
	if (!HasResources(Costs))
	{
		return false;
	}

	for (const FResourceCost& Cost : Costs)
	{
		if (Cost.Amount <= 0)
		{
			continue;
		}

		const int32 NewAmount = GetResourceAmount(Cost.Rarity) - Cost.Amount;
		ResourceCounts.Add(Cost.Rarity, NewAmount);
		OnResourceChanged.Broadcast(Cost.Rarity, NewAmount);
	}

	return true;
}
