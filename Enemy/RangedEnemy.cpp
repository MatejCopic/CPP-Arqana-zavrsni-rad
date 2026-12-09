// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Enemy/RangedEnemy.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"
#include "TimerManager.h"
#include "Arqana/Projectile/RangedEnemyProjectile.h"
#include <Kismet/GameplayStatics.h>

ARangedEnemy::ARangedEnemy()
{
	// Set this character to call Tick() every frame. You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	//EnemyMovement->MaxWalkSpeed = 0;
	health = 50.0f;
	attackDamage = 5.0f;
	attackSpeed = 2.0f;
	ProjectileClass = ARangedEnemyProjectile::StaticClass();

	SetupEnemyMesh();

}

void ARangedEnemy::BeginPlay()
{
	Super::BeginPlay();

	GetWorldTimerManager().SetTimer(AttackTimerHandle, this, &ARangedEnemy::ShootProjectile, attackSpeed, true);
}

void ARangedEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
	if (PlayerController)
	{
		AActor* PlayerActor = PlayerController->GetPawn();
		if (PlayerActor)
		{
			FRotator LookAtRotation = (PlayerActor->GetActorLocation() - GetActorLocation()).Rotation();
			SetActorRotation(FRotator(0.0f, LookAtRotation.Yaw, 0.0f));
		}
	}
}

void ARangedEnemy::ShootProjectile()
{
	if (ProjectileClass)
	{
		FVector MuzzleLocation = EnemyMesh->GetSocketLocation(FName("Muzzle"));
		FRotator MuzzleRotation = GetActorRotation();

		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();

		ARangedEnemyProjectile* Arrow = GetWorld()->SpawnActor<ARangedEnemyProjectile>(ProjectileClass, MuzzleLocation, MuzzleRotation, SpawnParams);
		if (Arrow)
		{
			Arrow->SetDamage(attackDamage);

			APlayerController* PlayerController = UGameplayStatics::GetPlayerController(GetWorld(), 0);
			if (PlayerController)
			{
				AActor* PlayerActor = PlayerController->GetPawn();
				if (PlayerActor)
				{
					FVector LaunchDirection = (PlayerActor->GetActorLocation() - MuzzleLocation).GetSafeNormal();
					Arrow->ProjectileMovement->Velocity = LaunchDirection * Arrow->ProjectileMovement->InitialSpeed;
				}
			}
		}

	}
}

void ARangedEnemy::SetupEnemyMesh()
{
	if (EnemyMesh)
	{
		EnemyMesh->SetupAttachment(RootComponent);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh> EnemyMeshAsset(TEXT("SkeletalMesh'/Game/Meshes/skeleton.skeleton'"));
		if (EnemyMeshAsset.Succeeded())
		{
			EnemyMesh->SetSkeletalMesh(EnemyMeshAsset.Object);
		}

		EnemyMesh->SetSimulatePhysics(false);

		EnemyMesh->SetCollisionEnabled(ECollisionEnabled::QueryAndPhysics);
		EnemyMesh->SetCollisionObjectType(ECollisionChannel::ECC_Pawn);
		EnemyMesh->SetCollisionResponseToAllChannels(ECollisionResponse::ECR_Ignore);
		EnemyMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Visibility, ECollisionResponse::ECR_Block);
		EnemyMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldStatic, ECollisionResponse::ECR_Block);
		EnemyMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_WorldDynamic, ECollisionResponse::ECR_Block);
		EnemyMesh->SetCollisionResponseToChannel(ECollisionChannel::ECC_Pawn, ECollisionResponse::ECR_Block);

		EnemyMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	}
}

void ARangedEnemy::Die()
{
	Super::Die();
}

