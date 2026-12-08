// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/TDPlayerController.h"

#include "Core/TDGameState.h"
#include "Enemies/TDPath.h"
#include "Towers/TDTower.h"
#include "Components/InputComponent.h"
#include "Components/SplineComponent.h"
#include "DrawDebugHelpers.h"
#include "EngineUtils.h"
#include "Kismet/GameplayStatics.h"
#include "UI/TDHUDWidget.h"
#include "Blueprint/UserWidget.h"

ATDPlayerController::ATDPlayerController()
{
	bShowMouseCursor = true;
	PrimaryActorTick.bCanEverTick = true;
}

void ATDPlayerController::BeginPlay()
{
	Super::BeginPlay();

	// Maus bleibt sichtbar und frei beweglich, Klicks gehen trotzdem ans Spiel.
	FInputModeGameAndUI InputMode;
	InputMode.SetHideCursorDuringCapture(false);
	SetInputMode(InputMode);

	// HUD erzeugen und auf den Bildschirm legen.
	if (HUDWidgetClass)
	{
		HUDWidget = CreateWidget<UTDHUDWidget>(this, HUDWidgetClass);
		if (HUDWidget)
		{
			HUDWidget->AddToViewport();
		}
	}
}

void ATDPlayerController::SetupInputComponent()
{
	Super::SetupInputComponent();

	InputComponent->BindKey(EKeys::LeftMouseButton, IE_Pressed, this, &ATDPlayerController::HandleLeftClick);
	InputComponent->BindKey(EKeys::RightMouseButton, IE_Pressed, this, &ATDPlayerController::HandleRightClick);
}

void ATDPlayerController::BeginPlacement(int32 Index)
{
	CancelPlacement();
	SetSelectedTower(nullptr);

	if (!BuildableTowers.IsValidIndex(Index) || !BuildableTowers[Index])
	{
		return;
	}

	// Der Turm wird erzeugt, aber BeginPlay läuft erst bei FinishSpawning.
	PreviewTower = GetWorld()->SpawnActorDeferred<ATDTower>(BuildableTowers[Index], FTransform::Identity, this, nullptr,
		ESpawnActorCollisionHandlingMethod::AlwaysSpawn);

	if (PreviewTower)
	{
		PreviewTower->SetIsPreview(true);
		PreviewTower->FinishSpawning(FTransform::Identity);
		PreviewTower->SetActorEnableCollision(false);
	}
}

void ATDPlayerController::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	// Ausgewählten Turm mit weißem Reichweitenkreis markieren.
	if (IsValid(SelectedTower))
	{
		DrawDebugCircle(GetWorld(), SelectedTower->GetActorLocation() + FVector(0.f, 0.f, 5.f), SelectedTower->GetRange(), 48,
			FColor::White, false, -1.f, 0, 3.f, FVector(1.f, 0.f, 0.f), FVector(0.f, 1.f, 0.f), false);
	}

	if (!PreviewTower)
	{
		return;
	}

	// Check, was liegt unter dem Mauszeiger?
	FHitResult Hit;
	if (!GetHitResultUnderCursor(ECC_Visibility, false, Hit))
	{
		bCanPlaceHere = false;
		return;
	}

	PreviewTower->SetActorLocation(Hit.ImpactPoint);

	const ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>();
	const bool bCanAfford = TDGameState && TDGameState->GetGold() >= PreviewTower->GetCost();
	bCanPlaceHere = bCanAfford && IsLocationFree(Hit.ImpactPoint);

	// Reichweite als Kreis anzeigen: grün = bauen möglich, rot = nicht möglich.
	const FColor CircleColor = bCanPlaceHere ? FColor::Green : FColor::Red;
	DrawDebugCircle(GetWorld(), Hit.ImpactPoint + FVector(0.f, 0.f, 5.f), PreviewTower->GetRange(), 48, CircleColor,
		false, -1.f, 0, 3.f, FVector(1.f, 0.f, 0.f), FVector(0.f, 1.f, 0.f), false);
}

void ATDPlayerController::ConfirmPlacement()
{
	if (!PreviewTower || !bCanPlaceHere)
	{
		return;
	}

	ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>();
	if (!TDGameState || !TDGameState->TrySpendGold(PreviewTower->GetCost()))
	{
		return;
	}

	// Klasse und Position merken, Vorschau entfernen, echten Turm bauen.
	const TSubclassOf<ATDTower> TowerClass = PreviewTower->GetClass();
	const FVector Location = PreviewTower->GetActorLocation();

	CancelPlacement();
	GetWorld()->SpawnActor<ATDTower>(TowerClass, Location, FRotator::ZeroRotator);
}

void ATDPlayerController::CancelPlacement()
{
	if (PreviewTower)
	{
		PreviewTower->Destroy();
		PreviewTower = nullptr;
	}
	bCanPlaceHere = false;
}

bool ATDPlayerController::IsLocationFree(const FVector& Location) const
{
	// Zu nah an einem anderen Turm?
	for (TActorIterator<ATDTower> It(GetWorld()); It; ++It)
	{
		if (*It != PreviewTower && FVector::Dist2D(It->GetActorLocation(), Location) < MinTowerSpacing)
		{
			return false;
		}
	}

	// Auf dem Pfad?
	if (const ATDPath* Path = Cast<ATDPath>(UGameplayStatics::GetActorOfClass(this, ATDPath::StaticClass())))
	{
		const FVector ClosestOnPath = Path->GetSpline()->FindLocationClosestToWorldLocation(Location, ESplineCoordinateSpace::World);
		const float MinDistance = Path->GetPathWidth() * 0.5f + 50.f; // halbe Wegbreite + ungefährer Turmradius

		if (FVector::Dist2D(ClosestOnPath, Location) < MinDistance)
		{
			return false;
		}
	}

	return true;
}

void ATDPlayerController::HandleLeftClick()
{
	// Mit Vorschau: bauen. Ohne Vorschau: Turm auswählen.
	if (PreviewTower)
	{
		ConfirmPlacement();
	}
	else
	{
		SelectTowerUnderCursor();
	}
}

void ATDPlayerController::HandleRightClick()
{
	CancelPlacement();
	SetSelectedTower(nullptr);
}

void ATDPlayerController::SelectTowerUnderCursor()
{
	FHitResult Hit;
	if (GetHitResultUnderCursor(ECC_Visibility, false, Hit))
	{
		// Turm getroffen? Dann auswählen. Boden getroffen? Dann ergibt der Cast nullptr = Auswahl aufheben.
		SetSelectedTower(Cast<ATDTower>(Hit.GetActor()));
	}
}

void ATDPlayerController::UpgradeSelectedTower()
{
	if (!IsValid(SelectedTower) || !SelectedTower->CanUpgrade())
	{
		return;
	}

	ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>();
	if (TDGameState && TDGameState->TrySpendGold(SelectedTower->GetNextUpgrade()->Cost))
	{
		SelectedTower->ApplyUpgrade();
		OnSelectedTowerChanged.Broadcast(SelectedTower);
	}
}

void ATDPlayerController::SellSelectedTower()
{
	if (!IsValid(SelectedTower))
	{
		return;
	}

	if (ATDGameState* TDGameState = GetWorld()->GetGameState<ATDGameState>())
	{
		TDGameState->AddGold(SelectedTower->GetSellValue());
	}

	ATDTower* SoldTower = SelectedTower;
	SetSelectedTower(nullptr);
	SoldTower->Destroy();
}

void ATDPlayerController::SetSelectedTower(ATDTower* Tower)
{
	if (SelectedTower == Tower)
	{
		return;
	}

	SelectedTower = Tower;
	OnSelectedTowerChanged.Broadcast(SelectedTower);
}