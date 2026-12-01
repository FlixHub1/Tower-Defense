#include "Towers/TDProjectile.h"

#include "Enemies/TDEnemy.h"
#include "Components/SphereComponent.h"
#include "Components/StaticMeshComponent.h"
#include "GameFramework/ProjectileMovementComponent.h"

ATDProjectile::ATDProjectile()
{
	PrimaryActorTick.bCanEverTick = false;

	Collision = CreateDefaultSubobject<USphereComponent>(TEXT("Collision"));
	Collision->InitSphereRadius(15.f);
	Collision->SetCollisionProfileName(TEXT("OverlapAllDynamic"));
	Collision->SetGenerateOverlapEvents(true);
	RootComponent = Collision;

	Mesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Mesh"));
	Mesh->SetupAttachment(Collision);
	Mesh->SetCollisionEnabled(ECollisionEnabled::NoCollision);

	Movement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("Movement"));
	Movement->InitialSpeed = 1500.f;
	Movement->MaxSpeed = 1500.f;
	Movement->ProjectileGravityScale = 0.f;
	Movement->bRotationFollowsVelocity = true;
	Movement->bIsHomingProjectile = true;
	Movement->HomingAccelerationMagnitude = 20000.f;

	// Verfehlt das Projektil sein Ziel (z. B. weil es schon zerstört wurde), verschwindet es nach 3 Sekunden.
	InitialLifeSpan = 3.f;
}

void ATDProjectile::BeginPlay()
{
	Super::BeginPlay();
	Collision->OnComponentBeginOverlap.AddDynamic(this, &ATDProjectile::HandleOverlap);
}

void ATDProjectile::Launch(ATDEnemy* InTarget, int32 InDamage)
{
	Damage = InDamage;

	if (InTarget)
	{
		Movement->HomingTargetComponent = InTarget->GetRootComponent();
	}
}

void ATDProjectile::HandleOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (bHasHit)
	{
		return;
	}

	// Trifft jeden Gegner auf dem Weg, nicht nur das Ziel. So fühlt es sich wie bei Bloons an.
	if (ATDEnemy* Enemy = Cast<ATDEnemy>(OtherActor))
	{
		bHasHit = true;
		Enemy->ApplyHit(Damage);
		Destroy();
	}
}
