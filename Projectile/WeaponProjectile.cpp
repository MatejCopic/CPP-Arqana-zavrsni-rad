// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Projectile/WeaponProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Arqana/Enemy/BaseEnemy.h"
#include "Arqana/Player/PlayerCharacter.h"
#include <Kismet/GameplayStatics.h>

// Sets default values
AWeaponProjectile::AWeaponProjectile()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	damage = 0.0f;

	SetupProjectileMesh();
	SetupProjectileMovement();

	InitialLifeSpan = 3.0f;
	ProjectileMesh->OnComponentHit.AddDynamic(this, &AWeaponProjectile::OnHit);

}

// Called when the game starts or when spawned
void AWeaponProjectile::BeginPlay()
{
	Super::BeginPlay();
	PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(this, 0));
}

// Called every frame
void AWeaponProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWeaponProjectile::SetupProjectileMesh()
{
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	ProjectileMesh->SetCollisionProfileName("Projectile");
	RootComponent = ProjectileMesh;

	static ConstructorHelpers::FObjectFinder<UStaticMesh> ProjectileMeshAsset(TEXT("StaticMesh'/Game/Meshes/projectile.projectile'"));
	if (ProjectileMeshAsset.Succeeded())
	{
		ProjectileMesh->SetStaticMesh(ProjectileMeshAsset.Object);
	}
	ProjectileMesh->SetRelativeScale3D(FVector(0.3f));
}

void AWeaponProjectile::SetupProjectileMovement()
{
	ProjectileMovement = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovement"));
	ProjectileMovement->SetUpdatedComponent(ProjectileMesh);
	ProjectileMovement->InitialSpeed = 8000.f;
	ProjectileMovement->MaxSpeed = 8000.f;
	ProjectileMovement->bRotationFollowsVelocity = true;
	ProjectileMovement->bShouldBounce = false;
	ProjectileMovement->ProjectileGravityScale = 0.0f;
}

void AWeaponProjectile::OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	if (OtherActor && OtherActor != this && OtherComp)
	{
		//APlayerCharacter* PlayerCharacter = 
		ABaseEnemy* HitEnemy = Cast<ABaseEnemy>(OtherActor);
		if (HitEnemy)
		{
			if (FMath::FRand() <= PlayerCharacter->critChance)	//%
			{
				damage *= PlayerCharacter->crit;
			}
			UE_LOG(LogTemp, Warning, TEXT("---------------> Damage: %f"), damage);
			HitEnemy->TakeDamage(damage);
		}

		Destroy();
	}
}

void AWeaponProjectile::SetDamage(float NewDamage)
{
	damage = NewDamage;
}
