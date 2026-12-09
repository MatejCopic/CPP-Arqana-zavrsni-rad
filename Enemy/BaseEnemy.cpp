// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Enemy/BaseEnemy.h"
#include "Arqana/Player/PlayerCharacter.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Arqana/GameMode/GameManager.h"
#include "NavigationSystem.h"
#include <Kismet/GameplayStatics.h>

// Sets default values
ABaseEnemy::ABaseEnemy()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	health = 100.0f;
	movementSpeed = 150.0f;
	attackDamage = 10.0f;

	EnemyMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("EnemyMesh"));
	EnemyMovement = CreateDefaultSubobject<UCharacterMovementComponent>(TEXT("EnemyMovement"));
}

// Called when the game starts or when spawned
void ABaseEnemy::BeginPlay()
{
	Super::BeginPlay();

	AIController = Cast<AAIController>(GetController());
}

// Called every frame
void ABaseEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABaseEnemy::TakeDamage(float DamageAmount)
{
	health -= DamageAmount;
	if (health <= 0)
	{
		Die();
	}
}

void ABaseEnemy::Die()
{
	OnDeath();
	Destroy();
}

void ABaseEnemy::MoveToTarget(APlayerCharacter* Target)
{
	if (AIController && Target)
	{
		AIController->MoveToActor(Cast<AActor>(Target));
	}
}

void ABaseEnemy::OnDeath()
{
	AGameManager* GameManager = Cast<AGameManager>(UGameplayStatics::GetActorOfClass(GetWorld(), AGameManager::StaticClass()));
	if (GameManager)
	{
		FVector EnemyDeathLocation = GetActorLocation();
		GameManager->OnEnemyDefeated(EnemyDeathLocation);
	}
}


void ABaseEnemy::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

}


