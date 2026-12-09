// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Enemy/BaseEnemy.h"
#include "RangedEnemy.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API ARangedEnemy : public ABaseEnemy
{
	GENERATED_BODY()
	
public:
	ARangedEnemy();

protected:
	virtual void BeginPlay() override;

public:
	virtual void Tick(float DeltaTime) override;

	// Ranged attack function
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void ShootProjectile();

	UPROPERTY(EditAnywhere, Category = "Stats")
	float attackSpeed;

	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<AActor> ProjectileClass;

	UPROPERTY(EditAnywhere, Category = "Combat")
	UAnimMontage* ShootingMontage;

private:
	FTimerHandle AttackTimerHandle;

	void SetupEnemyMesh();
	void Die() override;
};
