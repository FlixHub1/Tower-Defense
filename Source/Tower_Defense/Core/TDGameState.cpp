#include "Core/TDGameState.h"

#include "Engine/Engine.h"

void ATDGameState::InitValues(int32 InGold, int32 InLives)
{
	Gold = InGold;
	Lives = InLives;
	OnGoldChanged.Broadcast(Gold);
	OnLivesChanged.Broadcast(Lives);
}

void ATDGameState::AddGold(int32 Amount)
{
	Gold += Amount;
	OnGoldChanged.Broadcast(Gold);
}

bool ATDGameState::TrySpendGold(int32 Amount)
{
	if (Amount > Gold)
	{
		return false;
	}

	Gold -= Amount;
	OnGoldChanged.Broadcast(Gold);
	return true;
}

void ATDGameState::RemoveLives(int32 Amount)
{
	Lives = FMath::Max(0, Lives - Amount);
	OnLivesChanged.Broadcast(Lives);
}
