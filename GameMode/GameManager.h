// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "GameManager.generated.h"

UENUM(BlueprintType)
enum class EUpgrade : uint8
{
	HealthUpgrade,
	DexterityUpgrade,
	StrengthUpgrade,
	CritDamageUpgrade,
	CritChanceUpgrade,
	AbilityCooldownUpgrade,

	MAX
};

UENUM(BlueprintType)
enum class EEffect : uint8
{
	HealthBuff,
	DexterityBuff,
	StrengthBuff,
	HealthDebuff,
	DexterityDebuff,
	StrengthDebuff
};

UCLASS()
class ARQANA_API AGameManager : public AActor
{
	GENERATED_BODY()

public:
	// Sets default values for this actor's properties
	AGameManager();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:
	// Called every frame
	virtual void Tick(float DeltaTime) override;
	void OnEnemyDefeated(FVector EnemyLocation);
	void DestroyLevel();

	UFUNCTION(BlueprintCallable, Category = "Gameplay")
	TArray<EUpgrade> RandomizeUpgradeOptions();

	bool isUpgrading;
	bool isActive;

	UFUNCTION(BlueprintCallable, Category = "Gameplay")
	void ApplyUpgrade(EUpgrade ChosenUpgrade);

	UFUNCTION(BlueprintCallable, Category = "Gameplay")
	void ApplyUpgradeShop();

	UPROPERTY(BlueprintReadWrite)
	int32 score;

	UPROPERTY(BlueprintReadWrite)
	int32 balance;

	UFUNCTION(BlueprintCallable)
	bool CheckBalance(int32 cost) const { return balance >= cost; }


	UPROPERTY(BlueprintReadWrite) bool isStrengthBuff;
	UPROPERTY(BlueprintReadWrite) bool isStrengthDebuff;
	UPROPERTY(BlueprintReadWrite) bool isDexterityBuff;
	UPROPERTY(BlueprintReadWrite) bool isDexterityDebuff;
	UPROPERTY(BlueprintReadWrite) bool isHealthBuff;
	UPROPERTY(BlueprintReadWrite) bool isHealthDebuff;

private:
	int32 CurrentLevel;
	int32 EnemiesRemaining;

	UPROPERTY()
	class AWorldGenerator* WorldGenerator;

	UPROPERTY(EditAnywhere, Category = "Gameplay")
	TSubclassOf<class ABaseEnemy> EnemyClass;

	/*UPROPERTY(EditAnywhere, Category = "Gameplay")
	TSubclassOf<class ABossEnemy> BossEnemyClass;*/

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AActor> RangedEnemyBlueprint;

	UPROPERTY(EditAnywhere, Category = "Spawning")
	TSubclassOf<AActor> BossEnemyBlueprint;

	UPROPERTY(EditAnywhere, Category = "NPC")
	TSubclassOf<ACharacter> NPCBlueprint;

	UPROPERTY(EditAnywhere, Category = "NPC")
	TSubclassOf<AActor> CoinCBlueprint;

	UPROPERTY(EditAnywhere, Category = "NPC")
	TSubclassOf<ACharacter> ShopNPCBlueprint;

	EUpgrade SelectRandomUpgrade();

	void DestroyNPCs();

	float EffectChance;
	bool EffectCheck();
	void ApplyEffect(EEffect effect);

	void StartLevel();
	void UpgradePlayer();
	void SpawnEnemies();
	void SpawnRangedEnemies();
	void SpawnBoss();
	FVector GetRandomSpawnLocation();

};
