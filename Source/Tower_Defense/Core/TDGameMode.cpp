#include "Core/TDGameMode.h"

#include "Enemies/TDEnemy.h"
#include "Enemies/TDPath.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

ATDGameMode::ATDGameMode()
{
	// Kein Spieler-Pawn: Die Ansicht kommt von einer festen Kamera in der Map
	// (CameraActor mit "Auto Activate for Player" = Player 0).
	DefaultPawnClass = nullptr;
}

void ATDGameMode::BeginPlay()
{
	Super::BeginPlay();

	Path = Cast<ATDPath>(UGameplayStatics::GetActorOfClass(this, ATDPath::StaticClass()));

	if (!Path)
	{
		UE_LOG(LogTemp, Error, TEXT("TDGameMode: Kein ATDPath in der Map gefunden."));
		return;
	}
	if (!EnemyClass)
	{
		UE_LOG(LogTemp, Error, TEXT("TDGameMode: EnemyClass ist nicht gesetzt (im Blueprint auf BP_Enemy stellen)."));
		return;
	}

	GetWorldTimerManager().SetTimer(SpawnTimer, this, &ATDGameMode::SpawnEnemy, SpawnInterval, true, 1.f);
}

void ATDGameMode::SpawnEnemy()
{
	if (SpawnedCount >= EnemiesToSpawn)
	{
		GetWorldTimerManager().ClearTimer(SpawnTimer);
		return;
	}

	FActorSpawnParameters Params;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	const FVector Location = Path->GetLocationAtDistance(0.f);
	const FRotator Rotation = Path->GetRotationAtDistance(0.f);

	if (ATDEnemy* Enemy = GetWorld()->SpawnActor<ATDEnemy>(EnemyClass, Location, Rotation, Params))
	{
		Enemy->Init(Path);
		++SpawnedCount;
	}
}
