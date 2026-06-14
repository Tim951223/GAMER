// Copyright Epic Games, Inc. All Rights Reserved.

#include "ResourceInventoryWidget.h"

#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Styling/SlateColor.h"

namespace
{
	FString GetRarityLabel(EResourceRarity Rarity)
	{
		switch (Rarity)
		{
		case EResourceRarity::Common: return TEXT("Common");
		case EResourceRarity::Uncommon: return TEXT("Uncommon");
		case EResourceRarity::Rare: return TEXT("Rare");
		case EResourceRarity::Epic: return TEXT("Epic");
		case EResourceRarity::Legendary: return TEXT("Legendary");
		default: return TEXT("Resource");
		}
	}
}

void UResourceInventoryWidget::NativeConstruct()
{
	Super::NativeConstruct();
}

TSharedRef<SWidget> UResourceInventoryWidget::RebuildWidget()
{
	BuildWidget();
	return Super::RebuildWidget();
}

void UResourceInventoryWidget::BuildWidget()
{
	if (!WidgetTree)
	{
		WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"));
	}

	if (!WidgetTree || WidgetTree->RootWidget)
	{
		return;
	}

	RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = RootCanvas;

	PanelBorder = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("PanelBorder"));
	PanelBorder->SetPadding(FMargin(14.0f));
	PanelBorder->SetBrushColor(FLinearColor(0.02f, 0.02f, 0.02f, 0.82f));
	RootCanvas->AddChild(PanelBorder);

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(PanelBorder->Slot))
	{
		CanvasSlot->SetAnchors(FAnchors(1.0f, 0.0f));
		CanvasSlot->SetAlignment(FVector2D(1.0f, 0.0f));
		CanvasSlot->SetPosition(FVector2D(-300.0f, 20.0f));
	}

	RowsBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("RowsBox"));
	PanelBorder->SetContent(RowsBox);

	const EResourceRarity Rarities[] = {
		EResourceRarity::Common,
		EResourceRarity::Uncommon,
		EResourceRarity::Rare,
		EResourceRarity::Epic,
		EResourceRarity::Legendary
	};

	for (EResourceRarity Rarity : Rarities)
	{
		UTextBlock* RowText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), *FString::Printf(TEXT("Row_%s"), *GetRarityLabel(Rarity)));
		RowText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
		RowsBox->AddChildToVerticalBox(RowText);
		AmountLabels.Add(Rarity, RowText);
		RefreshRow(Rarity, 0);
	}
}

void UResourceInventoryWidget::SetResourceAmount(EResourceRarity Rarity, int32 Amount)
{
	RefreshRow(Rarity, Amount);
}

void UResourceInventoryWidget::RefreshRow(EResourceRarity Rarity, int32 Amount)
{
	if (UTextBlock** FoundLabel = AmountLabels.Find(Rarity))
	{
		if (UTextBlock* Label = *FoundLabel)
		{
			Label->SetText(FText::FromString(FString::Printf(TEXT("%s: %d"), *GetRarityLabel(Rarity), Amount)));
		}
	}
}
