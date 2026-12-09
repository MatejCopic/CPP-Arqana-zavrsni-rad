// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "WorldGenerator.generated.h"

UCLASS()
class ARQANA_API AWorldGenerator : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	AWorldGenerator();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;


	FVector GetHexWorldPosition(int32 Q, int32 R);

	void PlaceGroundTile(FVector Location);
	void PlaceTowerTile(FVector Location);
	void PlaceGroundTrapTile(FVector Location);

	float GetPerlinNoiseValue(int32 Q, int32 R);

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	TArray<FVector> GetSpawnableLocations() const { return SpawnableLocations; }
	const TArray<AActor*>& GetSpawnedTowerTiles() const { return SpawnedTowerTiles; }

	void GenerateLevel();
	void DestroyGeneratedTiles();


private:
	UPROPERTY(EditAnywhere, Category = "Generation")
	int32 LevelRadius;

	UPROPERTY(EditAnywhere, Category = "Generation")
	TSubclassOf<AActor> GroundTileBlueprint;

	UPROPERTY(EditAnywhere, Category = "Generation")
	TSubclassOf<AActor> TowerTileBlueprint;

	UPROPERTY(EditAnywhere, Category = "Generation")
	TSubclassOf<AActor> GroundTrapTileBlueprint;

	UPROPERTY(EditAnywhere, Category = "Generation")
	float HexSize;

	UPROPERTY(EditAnywhere, Category = "Generation")
	float NoiseScale;

	UPROPERTY(EditAnywhere, Category = "Generation")
	float HeightScale;

	UPROPERTY(EditAnywhere, Category = "Generation")
	int32 Seed;

	UPROPERTY(EditAnywhere, Category = "Generation")
	int32 MaxTowers;

	UPROPERTY(EditAnywhere, Category = "Generation")
	int32 MaxTraps;

	TArray<FVector> SpawnableLocations;

	TArray<AActor*> SpawnedGroundTiles;
	TArray<AActor*> SpawnedTowerTiles;
	TArray<AActor*> SpawnedGroundTrapTiles;
};
