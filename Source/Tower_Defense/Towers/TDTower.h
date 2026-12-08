// Tower Defense - Turm, der Gegner in Reichweite sucht und beschießt.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDTower.generated.h"

class USceneComponent;
class USphereComponent;
class UStaticMeshComponent;
class ATDEnemy;
class ATDProjectile;

/** Eine Upgrade-Stufe. Werte werden zu den aktuellen Turmwerten addiert bzw. multipliziert. */
USTRUCT(BlueprintType)
struct FTDTowerUpgrade
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	FText Name;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0"))
	int32 Cost = 10;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0"))
	int32 BonusDamage = 0;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0"))
	float BonusRange = 0.f;

	/** 1.0 = unverändert, 0.6 = Abstand zwischen Schüssen auf 60 %, also deutlich schneller. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.1", ClampMax = "1.0"))
	float FireIntervalMultiplier = 1.f;
};

UCLASS()
class TOWER_DEFENSE_API ATDTower : public AActor
{
	GENERATED_BODY()

public:
	ATDTower();

	virtual void OnConstruction(const FTransform& Transform) override;
	virtual void Tick(float DeltaTime) override;

	/** Vorschau-Türme schießen nicht. */
	void SetIsPreview(bool bInIsPreview) { bIsPreview = bInIsPreview; }

	int32 GetCost() const { return Cost; }
	float GetRange() const { return Range; }

	FText GetDisplayName() const { return DisplayName; }

	bool CanUpgrade() const { return Upgrades.IsValidIndex(UpgradeLevel); }

	/** Nächste Upgrade-Stufe oder nullptr, wenn alles gekauft ist. */
	const FTDTowerUpgrade* GetNextUpgrade() const { return CanUpgrade() ? &Upgrades[UpgradeLevel] : nullptr; }

	int32 GetUpgradeLevel() const { return UpgradeLevel; }
	int32 GetMaxUpgradeLevel() const { return Upgrades.Num(); }

	/** Gold beim Verkaufen: Anteil von allem, was in diesen Turm geflossen ist. */
	int32 GetSellValue() const { return FMath::RoundToInt(TotalSpent * SellRatio); }

	/** Wendet die nächste Stufe an. Bezahlt wird vorher vom PlayerController. */
	void ApplyUpgrade();

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Root;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> BaseMesh;

	/** Dreht sich zum Ziel. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> TurretMesh;

	/** Hier entstehen die Projektile. Im Blueprint an die Spitze des Turms schieben. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USceneComponent> Muzzle;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> RangeSphere;

	/** Reichweite in cm. Wird auf die RangeSphere übertragen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tower", meta = (ClampMin = "50"))
	float Range = 600.f;

	/** Sekunden zwischen zwei Schüssen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tower", meta = (ClampMin = "0.05"))
	float FireInterval = 0.8f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tower", meta = (ClampMin = "1"))
	int32 Damage = 1;

	/** Wie schnell sich der Turm zum Ziel dreht. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tower", meta = (ClampMin = "0"))
	float TurnSpeed = 10.f;

	/** Im Blueprint auf BP_Projectile setzen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Tower")
	TSubclassOf<ATDProjectile> ProjectileClass;

	/** Preis in Gold. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tower", meta = (ClampMin = "0"))
	int32 Cost = 20;

	/** Name im Shop. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tower")
	FText DisplayName = INVTEXT("Turm");

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tower|Upgrades")
	TArray<FTDTowerUpgrade> Upgrades;

	/** Anteil des investierten Golds, den man beim Verkaufen zurückbekommt. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Tower|Upgrades", meta = (ClampMin = "0", ClampMax = "1"))
	float SellRatio = 0.7f;

	/** Im Blueprint ausgestalten, z. B. Turm größer machen oder Farbe ändern. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Tower")
	void OnUpgraded(int32 NewLevel);

private:
	/** Wählt das Ziel, das am weitesten gelaufen ist ("First"). M4: weitere Modi. */
	void UpdateTarget();

	void Fire();

	UPROPERTY(Transient)
	TWeakObjectPtr<ATDEnemy> Target;

	FTimerHandle TargetTimer;
	FTimerHandle FireTimer;

	bool bIsPreview = false;

	UPROPERTY(VisibleInstanceOnly, Category = "Tower|Upgrades")
	int32 UpgradeLevel = 0;

	/** Kaufpreis + alle Upgrades. Grundlage für den Verkaufswert. */
	int32 TotalSpent = 0;
};
