#include "Enemies/TDPath.h"
#include "Components/SplineComponent.h"
#include "Components/SplineMeshComponent.h"

ATDPath::ATDPath()
{
	PrimaryActorTick.bCanEverTick = false;

	Spline = CreateDefaultSubobject<USplineComponent>(TEXT("Spline"));
	RootComponent = Spline;
}

float ATDPath::GetLength() const
{
	return Spline->GetSplineLength();
}

FVector ATDPath::GetLocationAtDistance(float Distance) const
{
	return Spline->GetLocationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
}

FRotator ATDPath::GetRotationAtDistance(float Distance) const
{
	return Spline->GetRotationAtDistanceAlongSpline(Distance, ESplineCoordinateSpace::World);
}

/**
*	Erzeugt im Editor die SplineMesh-Komponenten, die das PathMesh entlang der Spline biegen.
*/
void ATDPath::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	if (!PathMesh)
	{
		return;
	}

	const float SplineLength = Spline->GetSplineLength();

	// Wie viele Stücke passen auf den Pfad? Mindestens eins.
	const int32 NumPieces = FMath::Max(1, FMath::CeilToInt(SplineLength / SegmentLength));

	// Tatsächliche Stücklänge, damit die Stücke genau bis zum Ende reichen.
	const float PieceLength = SplineLength / NumPieces;

	for (int32 Index = 0; Index < NumPieces; ++Index)
	{
		// 1. Komponente erzeugen und einrichten (unverändert)
		USplineMeshComponent* Segment = NewObject<USplineMeshComponent>(this);
		Segment->CreationMethod = EComponentCreationMethod::UserConstructionScript;
		Segment->SetMobility(EComponentMobility::Movable);
		Segment->SetStaticMesh(PathMesh);
		Segment->SetCollisionEnabled(ECollisionEnabled::NoCollision);
		if (PathMaterial)
		{
			Segment->SetMaterial(0, PathMaterial);
		}
		Segment->SetupAttachment(Spline);
		Segment->RegisterComponent();

		// 2. Anfang und Ende dieses Stücks über die Distanz auf der Spline bestimmen
		const float StartDistance = Index * PieceLength;
		const float EndDistance = (Index + 1) * PieceLength;

		const FVector StartPos = Spline->GetLocationAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::Local);
		const FVector EndPos = Spline->GetLocationAtDistanceAlongSpline(EndDistance, ESplineCoordinateSpace::Local);

		const FVector StartTangent = Spline->GetDirectionAtDistanceAlongSpline(StartDistance, ESplineCoordinateSpace::Local) * PieceLength;
		const FVector EndTangent = Spline->GetDirectionAtDistanceAlongSpline(EndDistance, ESplineCoordinateSpace::Local) * PieceLength;

		Segment->SetStartAndEnd(StartPos, StartTangent, EndPos, EndTangent);

		// 3. Würfel breit und flach machen (unverändert)
		const FVector2D Scale(PathWidth / 100.f, 0.02f);
		Segment->SetStartScale(Scale);
		Segment->SetEndScale(Scale);
	}
}
