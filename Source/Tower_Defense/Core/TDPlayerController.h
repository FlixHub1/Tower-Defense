// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDPlayerController.generated.h"

class ATDTower;
class UTDHUDWidget;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnTowerSelected, ATDTower*, Tower);

UCLASS()
class TOWER_DEFENSE_API ATDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDPlayerController();

	virtual void Tick(float DeltaTime) override;

	void BeginPlacement(int32 Index);

	TSubclassOf<ATDTower> GetBuildableTower(int32 Index) const
	{
		return BuildableTowers.IsValidIndex(Index) ? BuildableTowers[Index] : nullptr;
	}

	void UpgradeSelectedTower();
	void SellSelectedTower();
	ATDTower* GetSelectedTower() const { return SelectedTower; }

	/** Wird ausgelöst, wenn ein Turm ausgewählt, abgewählt oder aufgerüstet wird. */
	UPROPERTY(BlueprintAssignable, Category = "Building")
	FTDOnTowerSelected OnSelectedTowerChanged;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/** Baubare Türme. Index 0 = Taste 1, Index 1 = Taste 2, Index 2 = Taste 3. */
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	TArray<TSubclassOf<ATDTower>> BuildableTowers;

	/** Mindestabstand zwischen zwei Türmen in cm. */
	UPROPERTY(EditDefaultsOnly, Category = "Building", meta = (ClampMin = "0"))
	float MinTowerSpacing = 120.f;

	/** Im Blueprint auf WBP_HUD setzen. */
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UTDHUDWidget> HUDWidgetClass;

private:
	void SelectTower1() { BeginPlacement(0); }
	void SelectTower2() { BeginPlacement(1); }
	void SelectTower3() { BeginPlacement(2); }

	void ConfirmPlacement();
	void CancelPlacement();
	bool IsLocationFree(const FVector& Location) const;

	UPROPERTY(Transient)
	TObjectPtr<ATDTower> PreviewTower;

	bool bCanPlaceHere = false;

	UPROPERTY(Transient)
	TObjectPtr<UTDHUDWidget> HUDWidget;

	void HandleLeftClick();
	void HandleRightClick();
	void SelectTowerUnderCursor();

	UPROPERTY(Transient)
	TObjectPtr<ATDTower> SelectedTower;

	void SetSelectedTower(ATDTower* Tower);
};
