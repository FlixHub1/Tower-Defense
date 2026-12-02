#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "TDGameState.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(FTDOnValueChanged, int32, NewValue);

UCLASS()
class TOWER_DEFENSE_API ATDGameState : public AGameStateBase
{
	GENERATED_BODY()

public:
	void InitValues(int32 InGold, int32 InLives);

	void AddGold(int32 Amount);

	/** Zieht Gold ab, falls genug da ist. Gibt zurück, ob es geklappt hat. */
	bool TrySpendGold(int32 Amount);

	void RemoveLives(int32 Amount);

	UFUNCTION(BlueprintPure, Category = "Economy")
	int32 GetGold() const { return Gold; }

	UFUNCTION(BlueprintPure, Category = "Economy")
	int32 GetLives() const { return Lives; }

	/** Für die UI in M5: wird bei jeder Änderung ausgelöst. */
	UPROPERTY(BlueprintAssignable, Category = "Economy")
	FTDOnValueChanged OnGoldChanged;

	UPROPERTY(BlueprintAssignable, Category = "Economy")
	FTDOnValueChanged OnLivesChanged;

private:
	void ShowDebugValues() const;

	UPROPERTY(VisibleInstanceOnly, Category = "Economy")
	int32 Gold = 0;

	UPROPERTY(VisibleInstanceOnly, Category = "Economy")
	int32 Lives = 0;
};