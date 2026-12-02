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

}

