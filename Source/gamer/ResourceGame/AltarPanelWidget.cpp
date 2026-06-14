// Copyright Epic Games, Inc. All Rights Reserved.

#include "AltarPanelWidget.h"

#include "SummoningAltar.h"
#include "Blueprint/WidgetTree.h"
#include "Components/Border.h"
#include "Components/CanvasPanel.h"
#include "Components/CanvasPanelSlot.h"
#include "Components/ScrollBox.h"
#include "Components/SizeBox.h"
#include "Components/TextBlock.h"
#include "Components/VerticalBox.h"
#include "Input/Reply.h"
#include "Input/Events.h"
#include "InputCoreTypes.h"
#include "Styling/SlateColor.h"

void UAltarPanelWidget::NativeConstruct()
{
	Super::NativeConstruct();
	SetIsFocusable(true);
	BuildWidget();
	RefreshOfferList();
}

TSharedRef<SWidget> UAltarPanelWidget::RebuildWidget()
{
	BuildWidget();
	return Super::RebuildWidget();
}

void UAltarPanelWidget::SetupAltar(ASummoningAltar* InAltar)
{
	OwningAltar = InAltar;
	SelectedOfferIndex = 0;
	RefreshOfferList();
}

void UAltarPanelWidget::BuildWidget()
{
	if (!WidgetTree)
	{
		WidgetTree = NewObject<UWidgetTree>(this, TEXT("WidgetTree"));
	}

	if (!WidgetTree || WidgetTree->RootWidget)
	{
		return;
	}

	UCanvasPanel* RootCanvas = WidgetTree->ConstructWidget<UCanvasPanel>(UCanvasPanel::StaticClass(), TEXT("RootCanvas"));
	WidgetTree->RootWidget = RootCanvas;

	USizeBox* PanelSizeBox = WidgetTree->ConstructWidget<USizeBox>(USizeBox::StaticClass(), TEXT("PanelSizeBox"));
	PanelSizeBox->SetWidthOverride(620.0f);
	PanelSizeBox->SetHeightOverride(420.0f);
	RootCanvas->AddChild(PanelSizeBox);

	if (UCanvasPanelSlot* CanvasSlot = Cast<UCanvasPanelSlot>(PanelSizeBox->Slot))
	{
		CanvasSlot->SetAnchors(FAnchors(0.5f, 0.5f));
		CanvasSlot->SetAlignment(FVector2D(0.5f, 0.5f));
		CanvasSlot->SetPosition(FVector2D(0.0f, 0.0f));
	}

	UBorder* RootBorder = WidgetTree->ConstructWidget<UBorder>(UBorder::StaticClass(), TEXT("RootBorder"));
	RootBorder->SetPadding(FMargin(24.0f));
	RootBorder->SetBrushColor(FLinearColor(0.04f, 0.04f, 0.04f, 0.95f));
	PanelSizeBox->SetContent(RootBorder);

	UVerticalBox* MainColumn = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("MainColumn"));
	RootBorder->SetContent(MainColumn);

	TitleText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("TitleText"));
	TitleText->SetText(FText::FromString(TEXT("Altar Exchange")));
	TitleText->SetColorAndOpacity(FSlateColor(FLinearColor::White));
	MainColumn->AddChildToVerticalBox(TitleText);

	OfferScrollBox = WidgetTree->ConstructWidget<UScrollBox>(UScrollBox::StaticClass(), TEXT("OfferScrollBox"));
	OfferScrollBox->SetConsumeMouseWheel(EConsumeMouseWheel::Always);
	MainColumn->AddChildToVerticalBox(OfferScrollBox);

	OfferListBox = WidgetTree->ConstructWidget<UVerticalBox>(UVerticalBox::StaticClass(), TEXT("OfferListBox"));
	OfferScrollBox->AddChild(OfferListBox);

	HintText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("HintText"));
	HintText->SetText(FText::FromString(TEXT("Up/Down select, Enter buy, E close")));
	HintText->SetColorAndOpacity(FSlateColor(FLinearColor(0.85f, 0.85f, 0.85f, 1.0f)));
	MainColumn->AddChildToVerticalBox(HintText);
}

void UAltarPanelWidget::RefreshOfferList()
{
	if (!OfferListBox)
	{
		return;
	}

	OfferLineWidgets.Reset();
	OfferListBox->ClearChildren();

	if (!IsValid(OwningAltar))
	{
		if (TitleText)
		{
			TitleText->SetText(FText::FromString(TEXT("Altar Exchange")));
		}
		return;
	}

	if (TitleText)
	{
		TitleText->SetText(OwningAltar->GetPanelTitle());
	}

	const TArray<FAltarHeroOffer> Offers = OwningAltar->GetEffectiveOffers();
	SelectedOfferIndex = FMath::Clamp(SelectedOfferIndex, 0, FMath::Max(0, Offers.Num() - 1));

	if (Offers.Num() == 0)
	{
		UTextBlock* EmptyText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), TEXT("EmptyOffersText"));
		EmptyText->SetText(FText::FromString(TEXT("No heroes available")));
		EmptyText->SetColorAndOpacity(FSlateColor(FLinearColor::Yellow));
		OfferListBox->AddChildToVerticalBox(EmptyText);
		OfferLineWidgets.Add(EmptyText);
		return;
	}

	for (int32 Index = 0; Index < Offers.Num(); ++Index)
	{
		UTextBlock* LineText = WidgetTree->ConstructWidget<UTextBlock>(UTextBlock::StaticClass(), *FString::Printf(TEXT("OfferLine_%d"), Index));
		LineText->SetAutoWrapText(false);
		LineText->SetColorAndOpacity(FSlateColor(Index == SelectedOfferIndex ? FLinearColor::Yellow : FLinearColor::White));
		OfferListBox->AddChildToVerticalBox(LineText);
		OfferLineWidgets.Add(LineText);

		FString LineLabel = (Index == SelectedOfferIndex) ? TEXT("> ") : TEXT("  ");
		LineLabel += Offers[Index].DisplayName.IsEmpty() ? TEXT("Unnamed Hero") : Offers[Index].DisplayName.ToString();
		LineLabel += TEXT("  |  ");

		FString CostLabel;
		for (const FResourceCost& Cost : Offers[Index].RequiredResources)
		{
			if (Cost.Amount <= 0)
			{
				continue;
			}

			if (!CostLabel.IsEmpty())
			{
				CostLabel += TEXT("  ");
			}

			const UEnum* RarityEnum = StaticEnum<EResourceRarity>();
			const FString RarityName = RarityEnum
				? RarityEnum->GetDisplayNameTextByValue(static_cast<int64>(Cost.Rarity)).ToString()
				: TEXT("Resource");
			CostLabel += FString::Printf(TEXT("%s x%d"), *RarityName, Cost.Amount);
		}

		LineLabel += CostLabel.IsEmpty() ? TEXT("Free") : CostLabel;
		LineText->SetText(FText::FromString(LineLabel));
	}
}

void UAltarPanelWidget::MoveSelection(int32 Delta)
{
	if (!IsValid(OwningAltar))
	{
		return;
	}

	const int32 OfferCount = OwningAltar->GetEffectiveOffers().Num();
	if (OfferCount <= 0)
	{
		return;
	}

	SelectedOfferIndex = (SelectedOfferIndex + Delta) % OfferCount;
	if (SelectedOfferIndex < 0)
	{
		SelectedOfferIndex += OfferCount;
	}

	RefreshOfferList();
}

void UAltarPanelWidget::ConfirmSelection()
{
	if (!IsValid(OwningAltar))
	{
		return;
	}

	if (OwningAltar->TrySummonOffer(SelectedOfferIndex, OwningAltar->GetCurrentInteractor()))
	{
		ClosePanel();
	}
	else
	{
		RefreshOfferList();
	}
}

void UAltarPanelWidget::ClosePanel()
{
	if (IsValid(OwningAltar))
	{
		OwningAltar->ClosePanel();
	}
}

FReply UAltarPanelWidget::NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent)
{
	const FKey Key = InKeyEvent.GetKey();
	if (Key == EKeys::Up)
	{
		MoveSelection(-1);
		return FReply::Handled();
	}

	if (Key == EKeys::Down)
	{
		MoveSelection(1);
		return FReply::Handled();
	}

	if (Key == EKeys::Enter)
	{
		ConfirmSelection();
		return FReply::Handled();
	}

	if (Key == EKeys::E || Key == EKeys::Escape)
	{
		ClosePanel();
		return FReply::Handled();
	}

	return Super::NativeOnKeyDown(InGeometry, InKeyEvent);
}
