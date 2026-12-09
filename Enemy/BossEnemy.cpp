// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Enemy/BossEnemy.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include <Kismet/GameplayStatics.h>
#include "GameFramework/CharacterMovementComponent.h"
#include "Arqana/Player/PlayerCharacter.h"



ABossEnemy::ABossEnemy()
{
	health = 1000.0f;
	movementSpeed = 100.0f;
	attackDamage = 15.0f;
	AOEDamage = 25.0f;
	AOEAttackRadius = 600.0f;
	attackRange = 300.0f;

	SetupEnemyMesh();

	canAttack = true;
	isAttacking = false;
	isDoingAOE = false;
	isDead = false;
	isEnraged = false;

	AIControllerClass = AAIController::StaticClass();

	EnemyMovement->MaxWalkSpeed = movementSpeed;
}

void ABossEnemy::BeginPlay()
{
	Super::BeginPlay();

	GetWorld()->GetTimerManager().SetTimer(AOEAttackTimerHandle, this, &ABossEnemy::PerformAOEAttack, 10.0f, true);
}

void ABossEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (PlayerCharacter)
	{
		float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerCharacter->GetActorLocation());
		if (DistanceToPlayer <= attackRange)
		{
			NormalAttack();
		}
		else
		{
			MoveToTarget(PlayerCharacter);
		}
	}

	if (!isEnraged && health <= 500.0f)
	{
		Enrage();
	}
}

void ABossEnemy::PerformAOEAttack()
{
	isDoingAOE = true;

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (PlayerCharacter)
	{
		float Distance = FVector::Dist(GetActorLocation(), PlayerCharacter->GetActorLocation());
		if (Distance <= AOEAttackRadius && canAttack)
		{
			PlayerCharacter->TakeDamage(AOEDamage);
		}
	}

	GetWorld()->GetTimerManager().SetTimer(AOETimerHandle, this, &ABossEnemy::ResetAOEAnim, 2.25f, false);
}

void ABossEnemy::NormalAttack()
{
	isAttacking = true;
	canAttack = false;

	APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
	if (PlayerCharacter)
	{
		PlayerCharacter->TakeDamage(attackDamage);
	}

	GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, this, &ABossEnemy::ResetAttackAnim, 1.5f, false);
}

void ABossEnemy::Enrage()
{
	isEnraged = true;
	attackDamage *= 1.5f;
	movementSpeed *= 1.5f;
	EnemyMovement->MaxWalkSpeed = movementSpeed;
}

void ABossEnemy::SetupEnemyMesh()
{
	if (EnemyMesh)
	{
		EnemyMesh->SetupAttachment(RootComponent);

		static ConstructorHelpers::FObjectFinder<USkeletalMesh> EnemyMeshAsset(TEXT("SkeletalMesh'/Game/Meshes/troll.troll'"));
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

		//EnemyMesh->SetAnimationMode(EAnimationMode::AnimationSingleNode);
	}
}

void ABossEnemy::Die()
{
	isDead = true;
	EnemyMovement->StopMovementImmediately();
	GetCharacterMovement()->DisableMovement();
	AIController->StopMovement();
	GetWorld()->GetTimerManager().SetTimer(DeathTimerHandle, this, &ABossEnemy::DieDelay, 2.0f, false);
}

void ABossEnemy::DieDelay()
{
	Super::Die();
}

void ABossEnemy::ResetAttackAnim()
{
	isAttacking = false;
	canAttack = true;
}

void ABossEnemy::ResetAOEAnim()
{
	isDoingAOE = false;
}
