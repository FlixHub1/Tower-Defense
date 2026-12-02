#include "Core/TDGameState.h"

#include "Engine/Engine.h"

void ATDGameState::InitValues(int32 InGold, int32 InLives)
{
	Gold = InGold;
	Lives = InLives;
	OnGoldChanged.Broadcast(Gold);
	OnLivesChanged.Broadcast(Lives);
	ShowDebugValues();
}

void ATDGameState::AddGold(int32 Amount)
{
	Gold += Amount;
	OnGoldChanged.Broadcast(Gold);
	ShowDebugValues();
}

bool ATDGameState::TrySpendGold(int32 Amount)
{
	if (Amount > Gold)
	{
		return false;
	}

	Gold -= Amount;
	OnGoldChanged.Broadcast(Gold);
	ShowDebugValues();
	return true;
}

void ATDGameState::RemoveLives(int32 Amount)
{
	Lives = FMath::Max(0, Lives - Amount);
	OnLivesChanged.Broadcast(Lives);
	ShowDebugValues();
}

void ATDGameState::ShowDebugValues() const
{
	// Vorübergehende Anzeige oben links, bis es in M5 eine richtige UI gibt.
	if (GEngine)
	{
		GEngine->AddOnScreenDebugMessage(1, 999.f, FColor::Yellow, FString::Printf(TEXT("Gold: %d"), Gold));
		GEngine->AddOnScreenDebugMessage(2, 999.f, FColor::Red, FString::Printf(TEXT("Leben: %d"), Lives));
	}
}