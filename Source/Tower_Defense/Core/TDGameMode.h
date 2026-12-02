// Tower Defense - Spielablauf. In M1 nur ein einfacher Test-Spawner, ab M2 übernimmt der WaveManager.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDGameMode.generated.h"

class ATDEnemy;

UCLASS()
class TOWER_DEFENSE_API ATDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDGameMode();

	/** Wird vom Gegner aufgerufen, wenn eine Schicht platzt. */
	void OnEnemyPopped(const ATDEnemy* Enemy);

	/** Wird vom Gegner aufgerufen, wenn er das Ziel erreicht. */
	void OnEnemyReachedEnd(const ATDEnemy* Enemy);

protected:
	virtual void BeginPlay() override;

	UPROPERTY(EditDefaultsOnly, Category = "Rules", meta = (ClampMin = "0"))
	int32 StartGold = 50;

	UPROPERTY(EditDefaultsOnly, Category = "Rules", meta = (ClampMin = "1"))
	int32 StartLives = 10;


private:
	bool bGameOver = false;

};