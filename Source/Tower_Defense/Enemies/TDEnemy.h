// Tower Defense - Gegner, der dem Pfad folgt.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDEnemy.generated.h"

class USphereComponent;
class UStaticMeshComponent;
class ATDPath;

UCLASS()
class TOWER_DEFENSE_API ATDEnemy : public AActor
{
	GENERATED_BODY()

public:
	ATDEnemy();

	virtual void Tick(float DeltaTime) override;

	/** Setzt den Pfad und beginnt am Anfang oder da, wo der vorherige Gegner zerstört wroden ist.
	    Wird vom GameMode nach dem Spawnen aufgerufen. */
	void Init(ATDPath* InPath, float StartDistance = 0.f);

	/** Schaden durch ein Projektil. M2: statt zerstören eine Stufe herunter. */
	UFUNCTION(BlueprintCallable, Category = "Enemy")
	void ApplyHit(int32 Damage);

	/** Wie weit der Gegner schon gelaufen ist. Grundlage für das Targeting "First". */
	float GetDistanceAlongPath() const { return Distance; }

	UFUNCTION(BlueprintPure, Category = "Enemy")
	int32 GetGoldReward() const { return GoldReward; }

	/** Leben, die der Spieler verliert: 1 für diese Schicht + alle Schichten darunter. */
	int32 GetLivesDamage() const;

protected:
	virtual void BeginPlay() override;

	/** Im Blueprint ausgestalten: Effekt oder Sound bei Treffer. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Enemy")
	void OnHit();

	/** Im Blueprint ausgestalten: Effekt beim Erreichen des Ziels. */
	UFUNCTION(BlueprintImplementableEvent, Category = "Enemy")
	void OnReachedEnd();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<USphereComponent> Collision;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	TObjectPtr<UStaticMeshComponent> Mesh;

	/** Geschwindigkeit in cm pro Sekunde. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy", meta = (ClampMin = "0"))
	float Speed = 300.f;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	int32 MaxHealth = 5;

	/** Aktuelles Leben während des Spiels. Startet bei MaxHealth. */
	UPROPERTY(VisibleInstanceOnly, Category = "Enemy")
	int32 Health = 1;

	/** Höhe über dem Pfad, damit der Gegner nicht im Boden steckt. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Enemy")
	float HeightOffset = 50.f;

	/** Diese Stufe entsteht, wenn der Gegner zerstört wird. Leer = Gegner verschwindet ganz. */
	UPROPERTY(EditDefaultsOnly, Category = "Enemy")
	TSubclassOf<ATDEnemy> NextTier;

	/** Gold, wenn diese Schicht platzt. */
	UPROPERTY(EditDefaultsOnly, Category = "Enemy", meta = (ClampMin = "0"))
	int32 GoldReward = 1;

private:
	void ReachEnd();

	UPROPERTY(Transient)
	TObjectPtr<ATDPath> Path;

	float Distance = 0.f;
};
