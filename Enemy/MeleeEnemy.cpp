// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Enemy/MeleeEnemy.h"
#include "Arqana/Player/PlayerCharacter.h"
#include "Components/SkeletalMeshComponent.h"
#include "Animation/AnimMontage.h"
#include "Animation/AnimInstance.h"
#include "UObject/ConstructorHelpers.h"
#include "Kismet/GameplayStatics.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Runtime/AIModule/Classes/AIController.h"
#include "BrainComponent.h"


AMeleeEnemy::AMeleeEnemy()
{
    PrimaryActorTick.bCanEverTick = true;

    health = 1000.0f;
    movementSpeed = 75.0f;
    attackDamage = 5.0f;
    attackRange = 100.0f;
    attackInterval = 0.25;

    SetupEnemyMesh();

    canAttack = true;
    isAttacking = false;
    isDead = false;

    AIControllerClass = AAIController::StaticClass();

    EnemyMovement->MaxWalkSpeed = movementSpeed;
}

void AMeleeEnemy::BeginPlay()
{
    Super::BeginPlay();
    

}

void AMeleeEnemy::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
    if (PlayerCharacter)
    {
        float DistanceToPlayer = FVector::Dist(GetActorLocation(), PlayerCharacter->GetActorLocation());
        if (DistanceToPlayer <= attackRange && canAttack)
        {
            NormalAttack();
        }
        else
        {
            MoveToTarget(PlayerCharacter);
        }
    }
}

void AMeleeEnemy::NormalAttack()
{
    isAttacking = true;
    canAttack = false;

    APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));
    if (PlayerCharacter)
    {
        PlayerCharacter->TakeDamage(attackDamage);
    }

    GetWorld()->GetTimerManager().SetTimer(AttackTimerHandle, this, &AMeleeEnemy::ResetAttackAnim, 0.75f, false);
}


void AMeleeEnemy::SetupEnemyMesh()
{
    if (EnemyMesh)
    {
        EnemyMesh->SetupAttachment(RootComponent);

        static ConstructorHelpers::FObjectFinder<USkeletalMesh> EnemyMeshAsset(TEXT("SkeletalMesh'/Game/Meshes/zombie.zombie'"));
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

void AMeleeEnemy::DieDelay()
{
    Super::Die();
}

void AMeleeEnemy::ResetAttackAnim()
{
    isAttacking = false;
    canAttack = true;
}


void AMeleeEnemy::Die()
{
    isDead = true;
    EnemyMovement->StopMovementImmediately();
    GetCharacterMovement()->DisableMovement();
    AIController->StopMovement();
    GetWorld()->GetTimerManager().SetTimer(DeathTimerHandle, this, &AMeleeEnemy::DieDelay, 1.25f, false);
}

