#include "Enemies/TDEnemy.h"

#include "Enemies/TDPath.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "Kismet/GameplayStatics.h"

ATDEnemy::ATDEnemy()
{
	PrimaryActorTick.bCanEverTick = true;

	// Kollision nur zum Überlappen: Türme erkennen den Gegner, Projektile treffen ihn.
	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(40.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Collision->SetGenerateOverlapEvents(true);
	RootComponent = Collision;

	// Nur Optik, keine Kollision. Das Mesh wird im Blueprint gesetzt.
	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Collision);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);
}

void ATDEnemy::BeginPlay()
{
	Super::BeginPlay();

	Health = MaxHealth;

	// Fallback, falls der Gegner direkt in die Map gezogen statt gespawnt wurde.
	if (!Path)
	{
		Path = Cast<ATDPath>(UGameplayStatics::GetActorOfClass(this, ATDPath::StaticClass()));
	}
}

void ATDEnemy::Init(ATDPath* InPath, float StartDistance)
{
	Path = InPath;
	Distance = StartDistance;
}

void ATDEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!Path)
	{
		return;
	}

	Distance += Speed * DeltaTime;

	if (Distance >= Path->GetLength())
	{
		ReachEnd();
		return;
	}

	const FVector Location = Path->GetLocationAtDistance(Distance) + FVector(0.f, 0.f, HeightOffset);
	const FRotator Rotation = Path->GetRotationAtDistance(Distance);
	SetActorLocationAndRotation(Location, Rotation);
}

void ATDEnemy::ApplyHit(int32 Damage)
{
	if (IsActorBeingDestroyed())
	{
		return;
	}

	Health -= Damage;
	OnHit();

	if (Health <= 0)
	{
		if (NextTier)
		{
			FActorSpawnParameters Params;
			Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

			ATDEnemy* Child = GetWorld()->SpawnActor<ATDEnemy>(NextTier, GetActorLocation(), GetActorRotation(), Params);
			if (Child)
			{
				Child->Init(Path, Distance);
			}
		}

		Destroy();
	}
}

void ATDEnemy::ReachEnd()
{
	// M3: Leben im GameState abziehen.
	UE_LOG(LogTemp, Warning, TEXT("%s hat das Ziel erreicht."), *GetName());
	OnReachedEnd();
	Destroy();
}
