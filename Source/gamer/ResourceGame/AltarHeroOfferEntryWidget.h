// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ResourceTypes.h"
#include "AltarHeroOfferEntryWidget.generated.h"

class ASummoningAltar;
class UButton;
class UTextBlock;

UCLASS()
class GAMER_API UAltarHeroOfferEntryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetupOffer(int32 InOfferIndex, ASummoningAltar* InAltar, const FAltarHeroOffer& InOffer);
	void SetSelected(bool bInSelected);

protected:
	virtual void NativeConstruct() override;
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	UPROPERTY()
	TObjectPtr<ASummoningAltar> OwningAltar;

	UPROPERTY()
	int32 OfferIndex = INDEX_NONE;

	UPROPERTY()
	FAltarHeroOffer Offer;

	UPROPERTY()
	TObjectPtr<UButton> OfferButton;

	UPROPERTY()
	TObjectPtr<UTextBlock> OfferText;

	bool bSelected = false;

	void BuildWidget();
	void RefreshWidget();

	UFUNCTION()
	void HandleClicked();
};
