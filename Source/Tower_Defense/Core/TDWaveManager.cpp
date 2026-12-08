// Fill out your copyright notice in the Description page of Project Settings.


#include "Core/TDWaveManager.h"

#include "Enemies/TDEnemy.h"
#include "Enemies/TDPath.h"
#include "Components/InputComponent.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "EngineUtils.h"

ATDWaveManager::ATDWaveManager()
{
	PrimaryActorTick.bCanEverTick = false;
}

void ATDWaveManager::BeginPlay()
{
	Super::BeginPlay();

	Path = Cast<ATDPath>(UGameplayStatics::GetActorOfClass(this, ATDPath::StaticClass()));

	if (WaveTable)
	{
		WaveNames = WaveTable->GetRowNames();
	}

	// Vorübergehend: Leertaste startet die nächste Welle. Ab M5 übernimmt ein Button in der UI.
	if (APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0))
	{
		EnableInput(PlayerController);
		InputComponent->BindKey(EKeys::SpaceBar, IE_Pressed, this, &ATDWaveManager::StartNextWave);
	}

	// Auto-Start der ersten Welle, falls aktiviert.
	if (bAutoStartWaves)
	{
		GetWorldTimerManager().SetTimer(NextWaveTimer, this, &ATDWaveManager::StartNextWave, FMath::Max(TimeBetweenWaves, 0.01f), false);
	}
}

void ATDWaveManager::StartNextWave()
{
	// Bricht den Timer ab, falls die nächste Welle schon automatisch gestartet werden sollte.
	GetWorldTimerManager().ClearTimer(NextWaveTimer);

	if (bWaveRunning || !Path || !WaveTable)
	{
		return;
	}

	if (!WaveNames.IsValidIndex(CurrentWaveIndex + 1))
	{
		UE_LOG(LogTemp, Log, TEXT("Alle Wellen geschafft!"));
		return;
	}

	++CurrentWaveIndex;
	CurrentWave = WaveTable->FindRow<FTDWaveRow>(WaveNames[CurrentWaveIndex], TEXT("StartNextWave"));

	if (!CurrentWave || CurrentWave->Groups.Num() == 0)
	{
		return;
	}

	bWaveRunning = true;
	OnWaveStarted.Broadcast(GetCurrentWaveNumber());
	UE_LOG(LogTemp, Log, TEXT("Welle %d startet."), GetCurrentWaveNumber());
	StartGroup(0);
}

void ATDWaveManager::StartGroup(int32 GroupIndex)
{
	if (!CurrentWave->Groups.IsValidIndex(GroupIndex))
	{
		// Alles gespawnt, dann warten, bis alle Gegner weg sind.
		UE_LOG(LogTemp, Log, TEXT("Welle %d komplett gespawnt."), GetCurrentWaveNumber());
		GetWorldTimerManager().SetTimer(ClearCheckTimer, this, &ATDWaveManager::CheckWaveCleared, 0.25f, true);
		return;
	}

	CurrentGroupIndex = GroupIndex;
	SpawnedInGroup = 0;

	const FTDSpawnGroup& Group = CurrentWave->Groups[GroupIndex];
	GetWorldTimerManager().SetTimer(SpawnTimer, this, &ATDWaveManager::SpawnNext, Group.Interval, true, 0.f);
}

void ATDWaveManager::SpawnNext()
{
	const FTDSpawnGroup& Group = CurrentWave->Groups[CurrentGroupIndex];

	if (Group.EnemyClass)
	{
		FActorSpawnParameters Params;
		Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

		const FVector Location = Path->GetLocationAtDistance(0.f);
		const FRotator Rotation = Path->GetRotationAtDistance(0.f);

		if (ATDEnemy* Enemy = GetWorld()->SpawnActor<ATDEnemy>(Group.EnemyClass, Location, Rotation, Params))
		{
			Enemy->Init(Path);
		}
	}

	++SpawnedInGroup;
	if (SpawnedInGroup >= Group.Count)
	{
		// Gruppe fertig: nach der Pause die nächste Gruppe starten.
		GetWorldTimerManager().ClearTimer(SpawnTimer);

		FTimerDelegate NextGroup = FTimerDelegate::CreateUObject(this, &ATDWaveManager::StartGroup, CurrentGroupIndex + 1);
		GetWorldTimerManager().SetTimer(SpawnTimer, NextGroup, FMath::Max(CurrentWave->DelayBetweenGroups, 0.01f), false);
	}
}

void ATDWaveManager::CheckWaveCleared()
{
	// Gibt es noch irgendeinen Gegner in der Welt? Dann ist die Welle nicht vorbei.
	for (TActorIterator<ATDEnemy> It(GetWorld()); It; ++It)
	{
		return;
	}

	// Kein Gegner mehr da: Welle geschafft.
	GetWorldTimerManager().ClearTimer(ClearCheckTimer);
	bWaveRunning = false;

	UE_LOG(LogTemp, Log, TEXT("Welle %d geschafft!"), GetCurrentWaveNumber());
	OnWaveCompleted.Broadcast(GetCurrentWaveNumber());

	if (GetCurrentWaveNumber() >= GetTotalWaves())
	{
		UE_LOG(LogTemp, Warning, TEXT("SIEG – alle Wellen geschafft!"));
		return;
	}

	if (bAutoStartWaves)
	{
		GetWorldTimerManager().SetTimer(NextWaveTimer, this, &ATDWaveManager::StartNextWave, FMath::Max(TimeBetweenWaves, 0.01f), false);
	}
}

