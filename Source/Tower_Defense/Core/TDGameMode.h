// Tower Defense - Spielablauf. In M1 nur ein einfacher Test-Spawner, ab M2 übernimmt der WaveManager.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDGameMode.generated.h"

class ATDEnemy;
class ATDPath;

UCLASS()
class TOWER_DEFENSE_API ATDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDGameMode();

protected:
	virtual void BeginPlay() override;

	/** Im Blueprint auf BP_Enemy setzen. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Test Spawning")
	TSubclassOf<ATDEnemy> EnemyClass;

	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Test Spawning", meta = (ClampMin = "1"))
	int32 EnemiesToSpawn = 10;

	/** Sekunden zwischen zwei Gegnern. */
	UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Test Spawning", meta = (ClampMin = "0.1"))
	float SpawnInterval = 1.f;

private:
	void SpawnEnemy();

	UPROPERTY(Transient)
	TObjectPtr<ATDPath> Path;

	FTimerHandle SpawnTimer;
	int32 SpawnedCount = 0;
};
