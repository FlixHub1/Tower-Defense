// Tower Defense - Pfad, dem die Gegner folgen.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDPath.generated.h"

class USplineComponent;

/**
 * Ein Actor mit einer Spline. Die Punkte werden im Level-Editor gesetzt
 * (Spline-Punkt auswählen, mit Alt + Ziehen einen neuen Punkt erzeugen).
 */
UCLASS()
class TOWER_DEFENSE_API ATDPath : public AActor
{
	GENERATED_BODY()

public:
	ATDPath();

	USplineComponent* GetSpline() const { return Spline; }

	/** Gesamtlänge des Pfads in Unreal-Einheiten (cm). */
	float GetLength() const;

	/** Weltposition auf dem Pfad nach einer bestimmten Distanz. */
	FVector GetLocationAtDistance(float Distance) const;

	/** Blickrichtung auf dem Pfad nach einer bestimmten Distanz. */
	FRotator GetRotationAtDistance(float Distance) const;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Path")
	TObjectPtr<USplineComponent> Spline;
};
