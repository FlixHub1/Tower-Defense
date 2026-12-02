// Tower Defense - Spielablauf. In M1 nur ein einfacher Test-Spawner, ab M2 übernimmt der WaveManager.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "TDGameMode.generated.h"

UCLASS()
class TOWER_DEFENSE_API ATDGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ATDGameMode();

protected:
	virtual void BeginPlay() override;

};
