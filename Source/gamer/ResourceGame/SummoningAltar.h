// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "ResourceTypes.h"
#include "SummoningAltar.generated.h"

class APlayerController;
class APawn;
class UArrowComponent;
class UPointLightComponent;
class USphereComponent;
class UStaticMeshComponent;
class UTextRenderComponent;

UCLASS(Blueprintable)
class GAMER_API ASummoningAltar : public AActor
{
	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* Mesh;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USphereComponent* UseRange;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UArrowComponent* SummonPoint;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* RitualRing;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* InnerRitualRing;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* OuterRitualRing;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* AltarCore;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Set Dressing", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* PlatformBase;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Set Dressing", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* PlatformTop;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Set Dressing", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* PillarNorthWest;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Set Dressing", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* PillarNorthEast;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Set Dressing", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* PillarSouthWest;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Set Dressing", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* PillarSouthEast;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Set Dressing", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* FloorRing;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* SummonBeam;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* EnergyOrbA;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* EnergyOrbB;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Effects", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* EnergyOrbC;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals", meta = (AllowPrivateAccess = "true"))
	UPointLightComponent* AltarGlow;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Interaction", meta = (AllowPrivateAccess = "true"))
	UTextRenderComponent* InteractionPrompt;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Interaction", meta = (AllowPrivateAccess = "true"))
	UTextRenderComponent* OfferTitleText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Interaction", meta = (AllowPrivateAccess = "true"))
	UTextRenderComponent* OfferListText;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Visuals|Interaction", meta = (AllowPrivateAccess = "true"))
	UTextRenderComponent* OfferHintText;

protected:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Summoning")
	TArray<FResourceCost> RequiredResources;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Summoning")
	TSubclassOf<APawn> SummonedCharacterClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Summoning")
	TArray<FAltarHeroOffer> HeroOffers;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Summoning")
	bool bAutoSummonOnOverlap = false;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "UI")
	FText PanelTitle = FText::FromString(TEXT("Altar Exchange"));

	float SummonFlashTimeRemaining = 0.0f;

	TWeakObjectPtr<APawn> CurrentInteractor;

	TWeakObjectPtr<APlayerController> CurrentInteractorController;

	bool bInteractionInputBound = false;
	bool bOfferSelectionVisible = false;
	int32 SelectedOfferIndex = 0;

public:
	ASummoningAltar();

	virtual void Tick(float DeltaSeconds) override;

	UFUNCTION(BlueprintCallable, Category = "Summoning")
	bool TrySummon(AActor* ResourceOwner);

	UFUNCTION(BlueprintCallable, Category = "Summoning")
	bool TrySummonOffer(int32 OfferIndex, AActor* ResourceOwner);

	UFUNCTION(BlueprintPure, Category = "Summoning")
	TArray<FAltarHeroOffer> GetEffectiveOffers() const;

	UFUNCTION(BlueprintPure, Category = "UI")
	FText GetPanelTitle() const { return PanelTitle; }

	UFUNCTION(BlueprintPure, Category = "UI")
	AActor* GetCurrentInteractor() const { return CurrentInteractor.Get(); }

	UFUNCTION(BlueprintPure, Category = "Summoning")
	bool CanAffordOffer(const FAltarHeroOffer& Offer) const;

	void ClosePanel();
	void HandleInteractPressed();
	void SelectPreviousOffer();
	void SelectNextOffer();
	void ConfirmSelectedOffer();

protected:
	virtual void BeginPlay() override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

	void ApplyAltarMaterials();
	void EnsureInteractionBinding(APawn* InteractorPawn);
	void SetInteractionPromptVisible(bool bVisible);
	void SetOfferMenuVisible(bool bVisible);
	void RefreshOfferText();
	void ShowDebugState(const FText& DebugText);

	UFUNCTION()
	void OnUseRangeOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	UFUNCTION()
	void OnUseRangeEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

	UFUNCTION(BlueprintImplementableEvent, Category = "Summoning")
	void BP_OnSummonSucceeded(APawn* SummonedPawn);

	UFUNCTION(BlueprintImplementableEvent, Category = "Summoning")
	void BP_OnSummonFailed(AActor* ResourceOwner);
};
