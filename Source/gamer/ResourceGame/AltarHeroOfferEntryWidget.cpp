// Copyright Epic Games, Inc. All Rights Reserved.

#include "AltarHeroOfferEntryWidget.h"

#include "SummoningAltar.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Button.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "UObject/UnrealType.h"

namespace
{
	FText BuildCostText(const TArray<FResourceCost>& Costs)
	{
		FString CostString;
		for (int32 Index = 0; Index < Costs.Num(); ++Index)
		{
			const FResourceCost& Cost = Costs[Index];
			if (Cost.Amount <= 0)
			{
				continue;
			}

			if (!CostString.IsEmpty())
			{
				CostString += TEXT("  ");
			}

			const UEnum* RarityEnum = StaticEnum<EResourceRarity>();
			const FString RarityName = RarityEnum
				? RarityEnum->GetDisplayNameTextByValue(static_cast<int64>(Cost.Rarity)).ToString()
				: TEXT("Resource");
			CostString += FString::Printf(TEXT("%s x%d"), *RarityName, Cost.Amount);
		}

		return FText::FromString(CostString.IsEmpty() ? TEXT("Free") : CostString);
	}
}

void UAltarHeroOfferEntryWidget::NativeConstruct()
{
	Super::NativeConstruct();
	RefreshWidget();
}

TSharedRef<SWidget> UAltarHeroOfferEntryWidget::RebuildWidget()
{
	BuildWidget();
	return Super::RebuildWidget();
}

void UAltarHeroOfferEntryWidget::SetupOffer(int32 InOfferIndex, ASummoningAltar* InAltar, const FAltarHeroOffer& InOffer)
{
	OfferIndex = InOfferIndex;
	OwningAltar = InAltar;
	Offer = InOffer;
	RefreshWidget();
}

void UAltarHeroOfferEntryWidget::SetSelected(bool bInSelected)
{
	bSelected = bInSelected;
	RefreshWidget();
}

void UAltarHeroOfferEntryWidget::BuildWidget()
{
	if (!WidgetTree || OfferButton)
	{
		return;
	}

	USizeBox* OuterBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("OuterBox"));
	OuterBox->SetWidthOverride(560.0f);
	OuterBox->SetMinDesiredWidth(560.0f);
	WidgetTree->RootWidget = OuterBox;

	OfferButton = WidgetTree->ConstructWidget<UButton>(UButton::StaticClass(), TEXT("OfferButton"));
	OuterBox->SetContent(OfferButton);

	OfferText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("OfferText"));
	OfferText->SetAutoWrapText(false);
	OfferText->SetJustification(ETextJustify::Left);
	OfferText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	OfferButton->SetContent(OfferText);

	OfferButton->OnClicked.AddDynamic(this, &UAltarHeroOfferEntryWidget::HandleClicked);
}

void UAltarHeroOfferEntryWidget::RefreshWidget()
{
	if (!OfferText || !OfferButton)
	{
		return;
	}

	const bool bCanAfford = IsValid(OwningAltar) && OwningAltar->CanAffordOffer(Offer);
	FString ButtonLabel = bSelected ? TEXT("> ") : TEXT("  ");
	ButtonLabel += Offer.DisplayName.IsEmpty() ? TEXT("Unnamed Hero") : Offer.DisplayName.ToString();
	ButtonLabel += TEXT("  |  ");
	ButtonLabel += BuildCostText(Offer.RequiredResources).ToString();
	if (!bCanAfford)
	{
		ButtonLabel += TEXT("  |  Not enough resources");
	}

	OfferText->SetText(FText::FromString(ButtonLabel));
	OfferButton->SetIsEnabled(bCanAfford);
}

void UAltarHeroOfferEntryWidget::HandleClicked()
{
	if (IsValid(OwningAltar))
	{
		OwningAltar->TrySummonOffer(OfferIndex, OwningAltar->GetCurrentInteractor());
	}
}
