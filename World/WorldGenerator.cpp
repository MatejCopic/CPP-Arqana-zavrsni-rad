// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/World/WorldGenerator.h"
#include "Engine/World.h"
#include "Kismet/GameplayStatics.h"
#include "Math/UnrealMathUtility.h"

// Sets default values
AWorldGenerator::AWorldGenerator()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	NoiseScale = 0.1f;
    HeightScale = 175.0f;
    HexSize = 99.0f;
    LevelRadius = 20;
    MaxTowers = 6;
    MaxTraps = 100;
}

// Called when the game starts or when spawned
void AWorldGenerator::BeginPlay()
{
	Super::BeginPlay();
    Seed = FMath::Rand();
}

// Called every frame
void AWorldGenerator::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWorldGenerator::GenerateLevel()
{
    SpawnedGroundTiles.Empty();
    SpawnedTowerTiles.Empty();
    SpawnedGroundTrapTiles.Empty();
    SpawnableLocations.Empty();

    int32 TrapCount = 0;

    for (int32 Q = -LevelRadius; Q <= LevelRadius; ++Q)
    {
        int32 R1 = FMath::Max(-LevelRadius, -Q - LevelRadius);
        int32 R2 = FMath::Min(LevelRadius, -Q + LevelRadius);
        for (int32 R = R1; R <= R2; ++R)
        {
            FVector TileLocation = GetHexWorldPosition(Q, R);
            
            PlaceGroundTile(TileLocation);
            SpawnableLocations.Add(TileLocation);

            float NoiseValue = GetPerlinNoiseValue(Q, R);

            if (TrapCount < MaxTraps && FMath::FRand() <= 0.1f)
            {
                PlaceGroundTrapTile(TileLocation);
                TrapCount++;
            }

            //if (NoiseValue > 0.5f) // Adjust threshold based on noise value range
            //{
            //    PlaceObstacle(TileLocation);
            //}

            //if (NoiseValue < -0.5f) // Adjust threshold based on noise value range
            //{
            //    PlacePointOfInterest(TileLocation);
            //}
        }
    }

    for (int32 i = 0; i < MaxTowers; ++i)
    {
        int32 Q = FMath::RandRange(-LevelRadius, LevelRadius);
        int32 R = FMath::RandRange(FMath::Max(-LevelRadius, -Q - LevelRadius), FMath::Min(LevelRadius, -Q + LevelRadius));
        FVector TowerLocation = GetHexWorldPosition(Q, R);
        PlaceTowerTile(TowerLocation);
    }
}

void AWorldGenerator::DestroyGeneratedTiles()
{
    for (AActor* Tile : SpawnedGroundTiles)
    {
        if (Tile)
        {
            Tile->Destroy();
        }
    }

    for (AActor* Tile : SpawnedTowerTiles)
    {
        if (Tile)
        {
            Tile->Destroy();
        }
    }

    for (AActor* Tile : SpawnedGroundTrapTiles)
    {
        if (Tile)
        {
            Tile->Destroy();
        }
    }
}

FVector AWorldGenerator::GetHexWorldPosition(int32 Q, int32 R)
{
    float X = HexSize * (3.0f / 2.0f) * Q;
    float Y = HexSize * FMath::Sqrt(3.0f) * (R + Q / 2.0f);

    float NoiseValue = FMath::PerlinNoise2D(FVector2D((Q + Seed) * NoiseScale, (R + Seed) * NoiseScale));
    float Z = NoiseValue * HeightScale;

    return FVector(X, Y, Z);
}

void AWorldGenerator::PlaceGroundTile(FVector Location)
{
    if (GroundTileBlueprint)
    {
        AActor* GroundTile = GetWorld()->SpawnActor<AActor>(GroundTileBlueprint, Location, FRotator::ZeroRotator);
        SpawnedGroundTiles.Add(GroundTile);
    }
}

void AWorldGenerator::PlaceTowerTile(FVector Location)
{
    if (TowerTileBlueprint)
    {
        AActor* TowerTile = GetWorld()->SpawnActor<AActor>(TowerTileBlueprint, Location, FRotator::ZeroRotator);
        SpawnedTowerTiles.Add(TowerTile);
    }
}

void AWorldGenerator::PlaceGroundTrapTile(FVector Location)
{
    if (GroundTrapTileBlueprint)
    {
        AActor* GroundTrapTile = GetWorld()->SpawnActor<AActor>(GroundTrapTileBlueprint, Location, FRotator::ZeroRotator);
        SpawnedGroundTrapTiles.Add(GroundTrapTile);
    }
}

float AWorldGenerator::GetPerlinNoiseValue(int32 Q, int32 R)
{
    float NoiseX = (Q + Seed) * NoiseScale;
    float NoiseY = (R + Seed) * NoiseScale;
    return FMath::PerlinNoise2D(FVector2D(NoiseX, NoiseY));
}