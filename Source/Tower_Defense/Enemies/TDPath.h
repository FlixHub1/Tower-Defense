// Tower Defense - Pfad, dem die Gegner folgen.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TDPath.generated.h"

class USplineComponent;
class UStaticMesh;
class UMaterialInterface;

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

	virtual void OnConstruction(const FTransform& Transform) override;

	USplineComponent* GetSpline() const { return Spline; }

	/** Gesamtlänge des Pfads in Unreal-Einheiten (cm). */
	float GetLength() const;

	/** Weltposition auf dem Pfad nach einer bestimmten Distanz. */
	FVector GetLocationAtDistance(float Distance) const;

	/** Blickrichtung auf dem Pfad nach einer bestimmten Distanz. */
	FRotator GetRotationAtDistance(float Distance) const;

	/** Breite des Pfads in Unreal-Einheiten (cm). */
	float GetPathWidth() const { return PathWidth; }

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Path")
	TObjectPtr<USplineComponent> Spline;

	/** Mesh, das entlang der Spline gebogen wird (z. B. Cube aus den Engine-Basic-Shapes). */
	UPROPERTY(EditAnywhere, Category = "Path|Visuals")
	TObjectPtr<UStaticMesh> PathMesh;

	/** Material der Fahrbahn, z. B. MI_Path. */
	UPROPERTY(EditAnywhere, Category = "Path|Visuals")
	TObjectPtr<UMaterialInterface> PathMaterial;

	/** Breite der Fahrbahn in cm. */
	UPROPERTY(EditAnywhere, Category = "Path|Visuals", meta = (ClampMin = "10"))
	float PathWidth = 150.f;

	/** Länge eines Fahrbahn-Stücks in cm. Kleiner = rundere Kurven, aber mehr Komponenten. */
	UPROPERTY(EditAnywhere, Category = "Path|Visuals", meta = (ClampMin = "10"))
	float SegmentLength = 50.f;
};
