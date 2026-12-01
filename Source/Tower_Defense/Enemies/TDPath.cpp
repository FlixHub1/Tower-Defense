#include "Enemies/TDPath.h"

#include "Components/SplineComponent.h"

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
