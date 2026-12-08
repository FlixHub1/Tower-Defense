// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "Engine/DataTable.h"
#include "TDWaveManager.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnWaveEvent, int32, WaveNumber);

class ATDEnemy;
class ATDPath;

/** Eine Gruppe gleicher Gegner innerhalb einer Welle. */
USTRUCT(BlueprintType)
struct FTDSpawnGroup
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TSubclassOf<ATDEnemy> EnemyClass;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "1"))
	int32 Count = 5;

	/** Sekunden zwischen zwei Gegnern dieser Gruppe. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0.05"))
	float Interval = 1.f;
};

/** Eine Zeile in DT_Waves = eine Welle. */
USTRUCT(BlueprintType)
struct FTDWaveRow : public FTableRowBase
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadOnly)
	TArray<FTDSpawnGroup> Groups;

	/** Pause in Sekunden zwischen zwei Gruppen. */
	UPROPERTY(EditAnywhere, BlueprintReadOnly, meta = (ClampMin = "0"))
	float DelayBetweenGroups = 1.f;
};

UCLASS()
class TOWER_DEFENSE_API ATDWaveManager : public AActor
{
	GENERATED_BODY()

public:
	ATDWaveManager();

	/** Startet die nächste Welle, falls gerade keine läuft. */
	UFUNCTION(BlueprintCallable, Category = "Waves")
	void StartNextWave();

	UFUNCTION(BlueprintPure, Category = "Waves")
	int32 GetCurrentWaveNumber() const { return CurrentWaveIndex + 1; }

	UFUNCTION(BlueprintPure, Category = "Waves")
	bool IsWaveRunning() const { return bWaveRunning; }

	UFUNCTION(BlueprintPure, Category = "Waves")
	int32 GetTotalWaves() const { return WaveNames.Num(); }

	/** Wird ausgelöst, wenn eine Welle startet. */
	UPROPERTY(BlueprintAssignable, Category = "Waves")
	FTDOnWaveEvent OnWaveStarted;

	/** Wird ausgelöst, wenn alle Gegner einer Welle weg sind. */
	UPROPERTY(BlueprintAssignable, Category = "Waves")
	FTDOnWaveEvent OnWaveCompleted;

protected:
	virtual void BeginPlay() override;

	/** Tabelle mit Zeilen vom Typ TDWaveRow. */
	UPROPERTY(EditAnywhere, Category = "Waves")
	TObjectPtr<UDataTable> WaveTable;

	/** Startet die nächste Welle automatisch, sobald die vorige komplett gespawnt ist. */
	UPROPERTY(EditAnywhere, Category = "Waves")
	bool bAutoStartWaves = false;

	/** Pause in Sekunden vor der nächsten Welle (nur mit Auto-Start). */
	UPROPERTY(EditAnywhere, Category = "Waves", meta = (ClampMin = "0", EditCondition = "bAutoStartWaves"))
	float TimeBetweenWaves = 2.f;

private:
	void StartGroup(int32 GroupIndex);
	void SpawnNext();

	UPROPERTY(Transient)
	TObjectPtr<ATDPath> Path;

	const FTDWaveRow* CurrentWave = nullptr;
	TArray<FName> WaveNames;

	int32 CurrentWaveIndex = -1;
	int32 CurrentGroupIndex = 0;
	int32 SpawnedInGroup = 0;
	bool bWaveRunning = false;

	FTimerHandle SpawnTimer;

	FTimerHandle NextWaveTimer;

	void CheckWaveCleared();

	FTimerHandle ClearCheckTimer;
};
