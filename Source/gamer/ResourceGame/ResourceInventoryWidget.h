// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ResourceTypes.h"
#include "ResourceInventoryWidget.generated.h"

class UBorder;
class UCanvasPanel;
class UTextBlock;
class UVerticalBox;

UCLASS()
class GAMER_API UResourceInventoryWidget : public UUserWidget
{
	GENERATED_BODY()

public:
	void SetResourceAmount(EResourceRarity Rarity, int32 Amount);

protected:
	virtual void NativeConstruct() override;
	virtual TSharedRef<SWidget> RebuildWidget() override;

private:
	UPROPERTY()
	TObjectPtr<UCanvasPanel> RootCanvas;

	UPROPERTY()
	TObjectPtr<UBorder> PanelBorder;

	UPROPERTY()
	TObjectPtr<UVerticalBox> RowsBox;

	UPROPERTY()
	TMap<EResourceRarity, UTextBlock*> AmountLabels;

	void BuildWidget();
	void RefreshRow(EResourceRarity Rarity, int32 Amount);
};
