// Fill out your copyright notice in the Description page of Project Settings.


#include "UI/TDHUDWidget.h"

#include "Components/Button.h"
#include "Components/TextBlock.h"
#include "Core/TDGameState.h"
#include "Core/TDPlayerController.h"
#include "Core/TDWaveManager.h"
#include "Towers/TDTower.h"
#include "Kismet/GameplayStatics.h"

void UTDHUDWidget::NativeConstruct()
{
	Super::NativeConstruct();

	// Gold und Leben: auf Änderungen hören und einmal sofort anzeigen.
	if (ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>())
	{
		TDGameState->OnGoldChanged.AddDynamic(this, &UTDHUDWidget::HandleGoldChanged);
		TDGameState->OnLivesChanged.AddDynamic(this, &UTDHUDWidget::HandleLivesChanged);
		HandleGoldChanged(TDGameState->GetGold());
		HandleLivesChanged(TDGameState->GetLives());
	}

	// Wellen
	WaveManager = Cast<ATDWaveManager>(UGameplayStatics::GetActorOfClass(this, ATDWaveManager::StaticClass()));
	if (WaveManager)
	{
		WaveManager->OnWaveStarted.AddDynamic(this, &UTDHUDWidget::HandleWaveEvent);
		WaveManager->OnWaveCompleted.AddDynamic(this, &UTDHUDWidget::HandleWaveEvent);
	}
	NextWaveButton->OnClicked.AddDynamic(this, &UTDHUDWidget::HandleNextWaveClicked);
	RefreshWave();

	// Turm-Buttons
	SetupTowerButton(0, TowerButton1, TowerLabel1);
	SetupTowerButton(1, TowerButton2, TowerLabel2);
	SetupTowerButton(2, TowerButton3, TowerLabel3);

	if (TowerButton1) TowerButton1->OnClicked.AddDynamic(this, &UTDHUDWidget::HandleTower1Clicked);
	if (TowerButton2) TowerButton2->OnClicked.AddDynamic(this, &UTDHUDWidget::HandleTower2Clicked);
	if (TowerButton3) TowerButton3->OnClicked.AddDynamic(this, &UTDHUDWidget::HandleTower3Clicked);

	// Turm-Panel
	if (ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>())
	{
		PC->OnSelectedTowerChanged.AddDynamic(this, &UTDHUDWidget::HandleSelectedTowerChanged);
	}
	UpgradeButton->OnClicked.AddDynamic(this, &UTDHUDWidget::HandleUpgradeClicked);
	SellButton->OnClicked.AddDynamic(this, &UTDHUDWidget::HandleSellClicked);
	RefreshTowerPanel();
}

void UTDHUDWidget::HandleGoldChanged(int32 NewGold)
{
	GoldText->SetText(FText::FromString(FString::Printf(TEXT("Gold: %d"), NewGold)));

	// Buttons ausgrauen, wenn man sich den Turm nicht leisten kann.
	RefreshTowerButton(0, TowerButton1, NewGold);
	RefreshTowerButton(1, TowerButton2, NewGold);
	RefreshTowerButton(2, TowerButton3, NewGold);

	RefreshTowerPanel();
}

void UTDHUDWidget::HandleLivesChanged(int32 NewLives)
{
	LivesText->SetText(FText::FromString(FString::Printf(TEXT("Leben: %d"), NewLives)));
}

void UTDHUDWidget::HandleWaveEvent(int32 WaveNumber)
{
	RefreshWave();
}

void UTDHUDWidget::RefreshWave()
{
	if (!WaveManager)
	{
		WaveText->SetText(INVTEXT("Keine Wellen"));
		NextWaveButton->SetIsEnabled(false);
		return;
	}

	const int32 Current = WaveManager->GetCurrentWaveNumber();
	const int32 Total = WaveManager->GetTotalWaves();
	WaveText->SetText(FText::FromString(FString::Printf(TEXT("Welle %d / %d"), Current, Total)));

	// Nur klickbar, wenn keine Welle läuft und noch Wellen übrig sind.
	NextWaveButton->SetIsEnabled(!WaveManager->IsWaveRunning() && Current < Total);
}

void UTDHUDWidget::HandleNextWaveClicked()
{
	if (WaveManager)
	{
		WaveManager->StartNextWave();
	}
}

void UTDHUDWidget::HandleTower1Clicked()
{
	if (ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>()) PC->BeginPlacement(0);
}

void UTDHUDWidget::HandleTower2Clicked()
{
	if (ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>()) PC->BeginPlacement(1);
}

void UTDHUDWidget::HandleTower3Clicked()
{
	if (ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>()) PC->BeginPlacement(2);
}

void UTDHUDWidget::SetupTowerButton(int32 Index, UButton* Button, UTextBlock* Label)
{
	if (!Button)
	{
		return;
	}

	const ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>();
	const TSubclassOf<ATDTower> TowerClass = PC ? PC->GetBuildableTower(Index) : nullptr;

	// Kein Turm für diesen Platz eingetragen? Button ausblenden.
	if (!TowerClass)
	{
		Button->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	if (Label)
	{
		const ATDTower* Tower = TowerClass->GetDefaultObject<ATDTower>();
		Label->SetText(FText::FromString(FString::Printf(TEXT("%s (%d)"), *Tower->GetDisplayName().ToString(), Tower->GetCost())));
	}
}

void UTDHUDWidget::RefreshTowerButton(int32 Index, UButton* Button, int32 Gold)
{
	if (!Button)
	{
		return;
	}

	const ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>();
	const TSubclassOf<ATDTower> TowerClass = PC ? PC->GetBuildableTower(Index) : nullptr;

	if (TowerClass)
	{
		Button->SetIsEnabled(Gold >= TowerClass->GetDefaultObject<ATDTower>()->GetCost());
	}
}

void UTDHUDWidget::HandleSelectedTowerChanged(ATDTower* Tower)
{
	RefreshTowerPanel();
}

void UTDHUDWidget::HandleUpgradeClicked()
{
	if (ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>())
	{
		PC->UpgradeSelectedTower();
	}
}

void UTDHUDWidget::HandleSellClicked()
{
	if (ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>())
	{
		PC->SellSelectedTower();
	}
}

void UTDHUDWidget::RefreshTowerPanel()
{
	const ATDPlayerController* PC = GetOwningPlayer<ATDPlayerController>();
	ATDTower* Tower = PC ? PC->GetSelectedTower() : nullptr;

	// Nichts ausgewählt: Panel ausblenden.
	if (!IsValid(Tower))
	{
		TowerPanel->SetVisibility(ESlateVisibility::Collapsed);
		return;
	}

	TowerPanel->SetVisibility(ESlateVisibility::Visible);

	TowerNameText->SetText(Tower->GetDisplayName());
	TowerLevelText->SetText(FText::FromString(FString::Printf(TEXT("Level %d / %d"),
		Tower->GetUpgradeLevel(), Tower->GetMaxUpgradeLevel())));

	// Upgrade-Button
	if (const FTDTowerUpgrade* Next = Tower->GetNextUpgrade())
	{
		UpgradeLabel->SetText(FText::FromString(FString::Printf(TEXT("%s (%d)"), *Next->Name.ToString(), Next->Cost)));

		const ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>();
		UpgradeButton->SetIsEnabled(TDGameState && TDGameState->GetGold() >= Next->Cost);
	}
	else
	{
		UpgradeLabel->SetText(INVTEXT("Max Level"));
		UpgradeButton->SetIsEnabled(false);
	}

	// Verkaufen-Button
	SellLabel->SetText(FText::FromString(FString::Printf(TEXT("Sell (%d)"), Tower->GetSellValue())));
}