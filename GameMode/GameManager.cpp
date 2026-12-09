// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/GameMode/GameManager.h"
#include "Arqana/World/WorldGenerator.h"
#include "Arqana/Enemy/BaseEnemy.h"
#include "Arqana/Player/PlayerCharacter.h"
#include <Kismet/GameplayStatics.h>


// Sets default values
AGameManager::AGameManager()
{
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	CurrentLevel = 1;
	EffectChance = 0.45f;
	isUpgrading = false;
	isActive = false;
	score = 0;
	balance = 0;

	isStrengthBuff = false;
	isStrengthDebuff = false;
	isDexterityBuff = false;
	isDexterityDebuff = false;
	isHealthBuff = false;
	isHealthDebuff = false;
}

// Called when the game starts or when spawned
void AGameManager::BeginPlay()
{
	Super::BeginPlay();

	WorldGenerator = Cast<AWorldGenerator>(UGameplayStatics::GetActorOfClass(GetWorld(), AWorldGenerator::StaticClass()));
	if (WorldGenerator)
	{
		WorldGenerator->GenerateLevel();
	}

	StartLevel();
}

// Called every frame
void AGameManager::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (EnemiesRemaining <= 0)
	{
		if (!isUpgrading)
		{
			if (!isActive)
			{
				UpgradePlayer();
				isUpgrading = true;
			}
		}
		if (!isUpgrading)
		{
			CurrentLevel++;
			DestroyLevel();

			if (WorldGenerator)
			{
				WorldGenerator->GenerateLevel();
			}

			isStrengthBuff = false;
			isStrengthDebuff = false;
			isDexterityBuff = false;
			isDexterityDebuff = false;
			isHealthBuff = false;
			isHealthDebuff = false;

			StartLevel();
			isActive = false;
		}
	}
}

EUpgrade AGameManager::SelectRandomUpgrade()
{
	return static_cast<EUpgrade>(FMath::RandRange(0, static_cast<int32>(EUpgrade::MAX) - 1));
}

bool AGameManager::EffectCheck()
{
	return FMath::FRand() < EffectChance;
}

void AGameManager::ApplyEffect(EEffect effect)
{
	if (APlayerCharacter* Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0)))
	{
		Player->ApplyEffect(effect);
	}
}

void AGameManager::StartLevel()
{
	if (EffectCheck())
	{
		EEffect RandomEffect = static_cast<EEffect>(FMath::RandRange(0, static_cast<int32>(EEffect::StrengthDebuff)));

		switch (RandomEffect)
		{
		case EEffect::StrengthBuff:
			isStrengthBuff = true;
			break;
		case EEffect::StrengthDebuff:
			isStrengthDebuff = true;
			break;
		case EEffect::DexterityBuff:
			isDexterityBuff = true;
			break;
		case EEffect::DexterityDebuff:
			isDexterityDebuff = true;
			break;
		case EEffect::HealthBuff:
			isHealthBuff = true;
			break;
		case EEffect::HealthDebuff:
			isHealthDebuff = true;
			break;
		default:
			break;
		}

		ApplyEffect(RandomEffect);
	}

	if (CurrentLevel % 3 == 0)
	{
		SpawnBoss();
		SpawnEnemies();
		SpawnRangedEnemies();
	}
	else
	{
		SpawnEnemies();
		SpawnRangedEnemies();
	}
}

void AGameManager::OnEnemyDefeated(FVector EenemyLocation)
{
	EnemiesRemaining--;
	score++;

	FVector Offset(150.0f, 0.0f, 0.0f);
	EenemyLocation += Offset;
	
	if (CoinCBlueprint)
	{
		FActorSpawnParameters SpawnParams;
		GetWorld()->SpawnActor<AActor>(CoinCBlueprint, EenemyLocation, FRotator::ZeroRotator, SpawnParams);
	}
}

void AGameManager::DestroyLevel()
{
	if (WorldGenerator)
	{
		WorldGenerator->DestroyGeneratedTiles();
	}
}

TArray<EUpgrade> AGameManager::RandomizeUpgradeOptions()
{
	isActive = true;
	const int32 NumOptions = 3;
	TArray<EUpgrade> ChosenOptions;

	for (int32 i = 0; i < NumOptions; ++i)
	{
		EUpgrade Option = SelectRandomUpgrade();
		ChosenOptions.Add(Option);
	}

	return ChosenOptions;
}

void AGameManager::ApplyUpgrade(EUpgrade ChosenUpgrade)
{

	APlayerCharacter* Player = Cast<APlayerCharacter>(UGameplayStatics::GetPlayerCharacter(GetWorld(), 0));

	if (Player)
	{
		switch (ChosenUpgrade)
		{
		case EUpgrade::StrengthUpgrade:
			Player->strength *= 1.1f;
			break;
		case EUpgrade::HealthUpgrade:
			Player->health *= 1.1f;
			break;
		case EUpgrade::DexterityUpgrade:
			Player->dexterity *= 1.1f;
			break;
		case EUpgrade::AbilityCooldownUpgrade:
			Player->abilityCooldown -= 2;
			break;
		case EUpgrade::CritDamageUpgrade:
			Player->crit *= 1.1f;
			break;
		case EUpgrade::CritChanceUpgrade:
			Player->critChance *= 1.1f;
			break;
		default:
			break;
		}
	}
	
	isUpgrading = false;
	DestroyNPCs();
}

void AGameManager::ApplyUpgradeShop()
{
	isUpgrading = false;
	isActive = true;
	DestroyNPCs();
}

void AGameManager::DestroyNPCs()
{
	TArray<AActor*> npcs;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), NPCBlueprint, npcs);

	for (AActor* Actor : npcs)
	{
		ACharacter* NPC = Cast<ACharacter>(Actor);
		if (NPC && NPC->IsA(NPCBlueprint))
		{
			NPC->Destroy();
		}
	}

	TArray<AActor*> shopnpcs;
	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ShopNPCBlueprint, shopnpcs);

	for (AActor* Actor : shopnpcs)
	{
		ACharacter* shopNPC = Cast<ACharacter>(Actor);
		if (shopNPC && shopNPC->IsA(ShopNPCBlueprint))
		{
			shopNPC->Destroy();
		}
	}
}

void AGameManager::UpgradePlayer()
{
	FVector SpawnLocation = FVector(0.0f, 0.0f, 160.0f);

	FActorSpawnParameters SpawnParams;

	bool isShopRoll = FMath::FRand() < 0.55f;
	if (isShopRoll)
	{
		ACharacter* NPC = GetWorld()->SpawnActor<ACharacter>(ShopNPCBlueprint, SpawnLocation, FRotator::ZeroRotator, SpawnParams);

		if (NPC)
		{
			NPC->SetActorTickEnabled(false);	//?
		}
	}
	else
	{
		ACharacter* NPC = GetWorld()->SpawnActor<ACharacter>(NPCBlueprint, SpawnLocation, FRotator::ZeroRotator, SpawnParams);

		if (NPC)
		{
			NPC->SetActorTickEnabled(false);	//?
		}
	}
}

void AGameManager::SpawnEnemies()
{
	if (EnemyClass)
	{
		int32 NumberOfEnemies = FMath::RandRange(CurrentLevel + 1, CurrentLevel * 2);

		for (int32 i = 0; i < NumberOfEnemies; i++)
		{
			FVector SpawnLocation = GetRandomSpawnLocation();
			GetWorld()->SpawnActor<ABaseEnemy>(EnemyClass, SpawnLocation, FRotator::ZeroRotator);
		}

		EnemiesRemaining = NumberOfEnemies;
	}
}

void AGameManager::SpawnRangedEnemies()
{
	if (WorldGenerator && RangedEnemyBlueprint)
	{
		for (AActor* TowerTile : WorldGenerator->GetSpawnedTowerTiles())
		{
			if (TowerTile)
			{
				UStaticMeshComponent* MeshComponent = TowerTile->FindComponentByClass<UStaticMeshComponent>();
				if (MeshComponent)
				{
					FVector SocketLocation = MeshComponent->GetSocketLocation(FName("RangedEnemy"));
					GetWorld()->SpawnActor<ABaseEnemy>(RangedEnemyBlueprint, SocketLocation, FRotator::ZeroRotator);
					EnemiesRemaining++;
				}
			}
		}
	}
}

void AGameManager::SpawnBoss()
{
	if (BossEnemyBlueprint)
	{
		FVector SpawnLocation = GetRandomSpawnLocation();
		GetWorld()->SpawnActor<ABaseEnemy>(BossEnemyBlueprint, SpawnLocation, FRotator::ZeroRotator);
		EnemiesRemaining++;
	}
}

FVector AGameManager::GetRandomSpawnLocation()
{
	if (WorldGenerator)
	{
		const TArray<FVector>& SpawnableLocations = WorldGenerator->GetSpawnableLocations();
		if (SpawnableLocations.Num() > 0)
		{
			int32 index = FMath::RandRange(0, SpawnableLocations.Num() - 1);
			return SpawnableLocations[index];
		}
	}
	return FVector::ZeroVector; // default
}

