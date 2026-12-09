// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Enemy/BaseEnemy.h"
#include "BossEnemy.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API ABossEnemy : public ABaseEnemy
{
	GENERATED_BODY()
	

public:
	// Sets default values for this character's properties
	ABossEnemy();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Boss special ability: AoE attack
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PerformAOEAttack();

	// Normal attack
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void NormalAttack();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Enrage();

	UPROPERTY(BlueprintReadWrite, Category = "Combat")
	bool isEnraged;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AOEDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AOEAttackRadius;

	FTimerHandle AOEAttackTimerHandle;

	UFUNCTION(BlueprintCallable, Category = "Animations")
	bool isAttackingF() const { return isAttacking; }

	UFUNCTION(BlueprintCallable, Category = "Animations")
	bool isDoingAOEF() const { return isDoingAOE; }

	UFUNCTION(BlueprintCallable, Category = "Animations")
	bool isDeadF() const { return isDead; }

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	bool isAttacking;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	bool isDoingAOE;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animations")
	bool isDead;

	FTimerHandle AttackTimerHandle;
	FTimerHandle AOETimerHandle;
	FTimerHandle DeathTimerHandle;

private:
	void SetupEnemyMesh();
	void Die() override;
	void DieDelay();

	bool canAttack;

	void ResetAttackAnim();
	void ResetAOEAnim();
};
