#include "Core/TDGameMode.h"

#include "Core/TDGameState.h"
#include "Enemies/TDEnemy.h"
#include "Kismet/GameplayStatics.h"
#include "Core/TDPlayerController.h"

ATDGameMode::ATDGameMode()
{
	// Kein Spieler-Pawn: Die Ansicht kommt von einer festen Kamera in der Map
	// (CameraActor mit "Auto Activate for Player" = Player 0).
	DefaultPawnClass = nullptr;

	GameStateClass = ATDGameState::StaticClass();

	PlayerControllerClass = ATDPlayerController::StaticClass();
}

void ATDGameMode::BeginPlay()
{
	Super::BeginPlay();

	if (ATDGameState* TDGameState = GetGameState<ATDGameState>())
	{
		TDGameState->InitValues(StartGold, StartLives);
	}
}

void ATDGameMode::OnEnemyPopped(const ATDEnemy* Enemy)
{
	if (ATDGameState* TDGameState = GetGameState<ATDGameState>())
	{
		TDGameState->AddGold(Enemy->GetGoldReward());
	}
}

void ATDGameMode::OnEnemyReachedEnd(const ATDEnemy* Enemy)
{
	ATDGameState* TDGameState = GetGameState<ATDGameState>();
	if (!TDGameState || bGameOver)
	{
		return;
	}

	TDGameState->RemoveLives(Enemy->GetLivesDamage());

	if (TDGameState->GetLives() <= 0)
	{
		bGameOver = true;
		UE_LOG(LogTemp, Warning, TEXT("GAME OVER"));
		UGameplayStatics::SetGamePaused(this, true);
	}
}

