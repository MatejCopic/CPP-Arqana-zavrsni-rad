// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Enemy/BaseEnemy.h"
#include "MeleeEnemy.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API AMeleeEnemy : public ABaseEnemy
{
	GENERATED_BODY()
	
public:
	AMeleeEnemy();

protected:
    virtual void BeginPlay() override;

    virtual void Tick(float DeltaTime) override;

public:
	float attackInterval;

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void NormalAttack();

	UFUNCTION(BlueprintCallable, Category = "Animations")
	bool isAttackingF() const { return isAttacking; }

	UFUNCTION(BlueprintCallable, Category = "Animations")
	bool isDeadF() const { return isDead; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	bool isAttacking;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	bool isDead;

	FTimerHandle AttackTimerHandle;
	FTimerHandle DeathTimerHandle;

private:
    void Die() override;
    void SetupEnemyMesh();
	void DieDelay();

	bool canAttack;

	void ResetAttackAnim();

};
