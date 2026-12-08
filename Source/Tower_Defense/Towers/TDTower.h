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

private:
	/** Wählt das Ziel, das am weitesten gelaufen ist ("First"). M4: weitere Modi. */
	void UpdateTarget();

	void Fire();

	UPROPERTY(Transient)
	TWeakObjectPtr<ATDEnemy> Target;

	FTimerHandle TargetTimer;
	FTimerHandle FireTimer;

	bool bIsPreview = false;
};
