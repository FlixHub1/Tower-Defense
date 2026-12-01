// Tower Defense - Projektil, das einem Gegner nachfliegt.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDProjectile.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class UProjectileMovementComponent;
class ATDEnemy;

UCLASS()
class TOWER_DEFENSE_API ATDProjectile : public AActor
{
	GENERATED_BODY()

public:
	ATDProjectile();

	/** Vom Turm direkt nach dem Spawnen aufgerufen. */
	void Launch(ATDEnemy* InTarget, int32 InDamage);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Geschwindigkeit und Zielsuche lassen sich im Blueprint an dieser Komponente einstellen. */
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UProjectileMovementComponent> Movement;

private:
	UFUNCTION()
	void HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult);

	int32 Damage = 1;
	bool bHasHit = false;
};
