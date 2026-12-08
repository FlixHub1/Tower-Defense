#include "Towers/TDTower.h"

#include "Enemies/TDEnemy.h"
#include "Towers/TDProjectile.h"
#include "Components/SceneComponent.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "TimerManager.h"

ATDTower::ATDTower()
{
	PrimaryActorTick.bCanEverTick = true;

	Root = CreateDefaultSubobject<USceneComponent>(TEXT("Root"));
	RootComponent = Root;

	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("BaseMesh"));
	BaseMesh->SetupAttachment(Root);

	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("TurretMesh"));
	TurretMesh->SetupAttachment(Root);
	TurretMesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Muzzle = CreateDefaultSubobject<USceneComponent>(TEXT("Muzzle"));
	Muzzle->SetupAttachment(TurretMesh);

	RangeSphere = CreateDefaultSubobject<USphereComponent>(TEXT("RangeSphere"));
	RangeSphere->SetupAttachment(Root);
	RangeSphere->InitSphereRadius(Range);
	RangeSphere->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	RangeSphere->SetGenerateOverlapEvents(true);
}

void ATDTower::OnConstruction(const FTransform& Transform)
{
	Super::OnConstruction(Transform);

	// Damit die Reichweite im Editor sofort sichtbar ist, wenn du den Wert änderst.
	RangeSphere->SetSphereRadius(Range);
}

void ATDTower::BeginPlay()
{
	Super::BeginPlay();

	// Vorschau-Türme
	if (bIsPreview)
	{
		return;
	}

	TotalSpent = Cost;

	GetWorldTimerManager().SetTimer(TargetTimer, this, &ATDTower::UpdateTarget, 0.1f, true);
	GetWorldTimerManager().SetTimer(FireTimer, this, &ATDTower::Fire, FireInterval, true);
}

void ATDTower::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	const ATDEnemy* Enemy = Target.Get();
	if (!Enemy)
	{
		return;
	}

	// Nur um die Hochachse drehen, damit der Turm nicht kippt.
	FRotator LookAt = (Enemy->GetActorLocation() - TurretMesh->GetComponentLocation()).Rotation();
	LookAt.Pitch = 0.f;
	LookAt.Roll = 0.f;

	const FRotator NewRotation = FMath::RInterpTo(TurretMesh->GetComponentRotation(), LookAt, DeltaTime, TurnSpeed);
	TurretMesh->SetWorldRotation(NewRotation);
}

void ATDTower::UpdateTarget()
{
	TArray<AActor*> Overlaps;
	RangeSphere->GetOverlappingActors(Overlaps, ATDEnemy::StaticClass());

	ATDEnemy* Best = nullptr;
	float BestDistance = -1.f;

	for (AActor* Actor : Overlaps)
	{
		ATDEnemy* Enemy = Cast<ATDEnemy>(Actor);
		if (IsValid(Enemy) && Enemy->GetDistanceAlongPath() > BestDistance)
		{
			BestDistance = Enemy->GetDistanceAlongPath();
			Best = Enemy;
		}
	}

	Target = Best;
}

void ATDTower::Fire()
{
	ATDEnemy* Enemy = Target.Get();
	if (!IsValid(Enemy) || !ProjectileClass)
	{
		return;
	}

	const FVector Start = Muzzle->GetComponentLocation();
	const FRotator Direction = (Enemy->GetActorLocation() - Start).Rotation();

	FActorSpawnParameters Params;
	Params.Owner = this;
	Params.SpawnCollisionHandlingOverride = ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

	if (ATDProjectile* Projectile = GetWorld()->SpawnActor<ATDProjectile>(ProjectileClass, Start, Direction, Params))
	{
		Projectile->Launch(Enemy, Damage);
	}
}

void ATDTower::ApplyUpgrade()
{
	const FTDTowerUpgrade* Upgrade = GetNextUpgrade();
	if (!Upgrade)
	{
		return;
	}

	Damage += Upgrade->BonusDamage;

	Range += Upgrade->BonusRange;
	RangeSphere->SetSphereRadius(Range);

	FireInterval *= Upgrade->FireIntervalMultiplier;
	GetWorldTimerManager().SetTimer(FireTimer, this, &ATDTower::Fire, FireInterval, true);

	TotalSpent += Upgrade->Cost;
	++UpgradeLevel;

	UE_LOG(LogTemp, Log, TEXT("%s ist jetzt Stufe %d (Schaden %d, Reichweite %.0f, Intervall %.2f s)"),
		*GetName(), UpgradeLevel, Damage, Range, FireInterval);

	OnUpgraded(UpgradeLevel);
}
