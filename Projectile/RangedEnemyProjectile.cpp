// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Projectile/RangedEnemyProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Arqana/Player/PlayerCharacter.h"
#include "Arqana/Enemy/BaseEnemy.h"
#include <Kismet/GameplayStatics.h>

// Sets default values
ARangedEnemyProjectile::ARangedEnemyProjectile()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	SetupProjectileMesh();
	SetupProjectileMovement();

	Damage = 0.0f;
	InitialLifeSpan = 3.0f;
	ArrowMesh->OnComponentHit.AddDynamic(this, &ARangedEnemyProjectile::OnHit);
}

// Called when the game starts or when spawned
void ARangedEnemyProjectile::BeginPlay()
{
	Super::BeginPlay();
	
	if (GetOwner())
	{
		ArrowMesh->IgnoreActorWhenMoving(GetOwner(), true);
	}
}

// Called every frame
void ARangedEnemyProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ARangedEnemyProjectile::SetDamage(float NewDamage)
{
	Damage = NewDamage;
}

void ARangedEnemyProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor && OtherActor != this && OtherComp)
	{

		APlayerCharacter* HitPlayer = Cast<APlayerCharacter>(OtherActor);
		if (HitPlayer)
		{
			HitPlayer->TakeDamage(Damage);
		}

		Destroy();
	}
}

void ARangedEnemyProjectile::SetupProjectileMesh()
{
	ArrowMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ArrowMesh"));
	ArrowMesh->SetCollisionProfileName(TEXT("Projectile"));
	RootComponent = ArrowMesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> ProjectileMeshAsset(TEXT("StaticMesh'/Game/Meshes/arrow.arrow'"));
	if (ProjectileMeshAsset.Succeeded())
	{
		ArrowMesh->SetStaticMesh(ProjectileMeshAsset.Object);
	}
}

void ARangedEnemyProjectile::SetupProjectileMovement()
{
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(ArrowMesh);
	ProjectileMovement->InitialSpeed = 6000.f;
	ProjectileMovement->MaxSpeed = 6000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
}

