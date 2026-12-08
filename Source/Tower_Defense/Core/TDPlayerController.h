// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TDPlayerController.generated.h"

class ATDTower;

UCLASS()
class TOWER_DEFENSE_API ATDPlayerController : public APlayerController
{
	GENERATED_BODY()

public:
	ATDPlayerController();

	virtual void Tick(float DeltaTime) override;

protected:
	virtual void BeginPlay() override;
	virtual void SetupInputComponent() override;

	/** Baubare Türme. Index 0 = Taste 1, Index 1 = Taste 2, Index 2 = Taste 3. */
	UPROPERTY(EditDefaultsOnly, Category = "Building")
	TArray<TSubclassOf<ATDTower>> BuildableTowers;

	/** Mindestabstand zwischen zwei Türmen in cm. */
	UPROPERTY(EditDefaultsOnly, Category = "Building", meta = (ClampMin = "0"))
	float MinTowerSpacing = 120.f;

private:
	void SelectTower1() { BeginPlacement(0); }
	void SelectTower2() { BeginPlacement(1); }
	void SelectTower3() { BeginPlacement(2); }

	void BeginPlacement(int32 Index);
	void ConfirmPlacement();
	void CancelPlacement();
	bool IsLocationFree(const FVector& Location) const;

	UPROPERTY(Transient)
	TObjectPtr<ATDTower> PreviewTower;

	bool bCanPlaceHere = false;
};
