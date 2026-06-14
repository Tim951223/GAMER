// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "Input/Reply.h"
#include "AltarPanelWidget.generated.h"

class ASummoningAltar;
class UCanvasPanel;
class UTextBlock;
class UVerticalBox;
class UScrollBox;
class USizeBox;
struct FGeometry;
struct FKeyEvent;

UCLASS()
class GAMER_API UAltarPanelWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetupAltar(ASummoningAltar* InAltar);
	void RefreshOfferList();

protected:
	virtual void NativeConstruct() override;
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	UPROPERTY()
	TObjectPtr<ASummoningAltar> OwningAltar;

	UPROPERTY()
	TObjectPtr<UTextBlock> TitleText;

	UPROPERTY()
	TObjectPtr<UScrollBox> OfferScrollBox;

	UPROPERTY()
	TObjectPtr<UVerticalBox> OfferListBox;

	UPROPERTY()
	TObjectPtr<UTextBlock> HintText;

	UPROPERTY()
	TArray<TObjectPtr<UTextBlock>> OfferLineWidgets;

	int32 SelectedOfferIndex = 0;

	void BuildWidget();
	void MoveSelection(int32 Delta);
	void ConfirmSelection();
	void ClosePanel();

	virtual FReply NativeOnKeyDown(const FGeometry& InGeometry, const FKeyEvent& InKeyEvent) override;
};
