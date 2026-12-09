// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "BaseEnemy.generated.h"

UCLASS()
class ARQANA_API ABaseEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this pawn's properties
	ABaseEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
    float health;

    UPROPERTY(EditAnywhere, Category = "Stats")
    float movementSpeed;

    UPROPERTY(EditAnywhere, Category = "Stats")
    float attackDamage;

    UPROPERTY(EditAnywhere, Category = "Stats")
    float attackRange;

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void TakeDamage(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category = "Combat")
    virtual void Die();

    UFUNCTION(BlueprintCallable, Category = "Movement")
    virtual void MoveToTarget(class APlayerCharacter* Target);

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
    USkeletalMeshComponent* EnemyMesh;

    UPROPERTY(EditAnywhere, Category = "Movement")
    class UCharacterMovementComponent* EnemyMovement;

    UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "AI")
    class AAIController* AIController;

    void OnDeath();

};
