// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "TDHUDWidget.generated.h"

class UButton;
class UTextBlock;
class ATDWaveManager;
class UWidget;
class ATDTower;

UCLASS()
class TOWER_DEFENSE_API UTDHUDWidget : public UUserWidget
{
	GENERATED_BODY()

protected:
	virtual void NativeConstruct() override;

	// --- Diese Namen müssen im Designer GENAU so heißen ---
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> GoldText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> LivesText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> WaveText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> NextWaveButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> TowerButton1;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerLabel1;

	// Optional: nur verbunden, wenn es sie im Designer gibt.
	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> TowerButton2;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TowerLabel2;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UButton> TowerButton3;

	UPROPERTY(meta = (BindWidgetOptional))
	TObjectPtr<UTextBlock> TowerLabel3;

	/** Container des Panels, wird ein- und ausgeblendet. */
	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UWidget> TowerPanel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerNameText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> TowerLevelText;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> UpgradeButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> UpgradeLabel;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UButton> SellButton;

	UPROPERTY(meta = (BindWidget))
	TObjectPtr<UTextBlock> SellLabel;

private:
	UFUNCTION()
	void HandleGoldChanged(int32 NewGold);

	UFUNCTION()
	void HandleLivesChanged(int32 NewLives);

	UFUNCTION()
	void HandleWaveEvent(int32 WaveNumber);

	UFUNCTION()
	void HandleNextWaveClicked();

	UFUNCTION()
	void HandleTower1Clicked();

	UFUNCTION()
	void HandleTower2Clicked();

	UFUNCTION()
	void HandleTower3Clicked();

	UFUNCTION()
	void HandleSelectedTowerChanged(ATDTower* Tower);

	UFUNCTION()
	void HandleUpgradeClicked();

	UFUNCTION()
	void HandleSellClicked();

	void RefreshTowerPanel();

	void RefreshWave();
	void SetupTowerButton(int32 Index, UButton* Button, UTextBlock* Label);
	void RefreshTowerButton(int32 Index, UButton* Button, int32 Gold);

	UPROPERTY(Transient)
	TObjectPtr<ATDWaveManager> WaveManager;


};