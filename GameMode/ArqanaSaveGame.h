// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/SaveGame.h"
#include "ArqanaSaveGame.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API UArqanaSaveGame : public USaveGame
{
	GENERATED_BODY()
	
public:
	UArqanaSaveGame();

	UPROPERTY(EditAnywhere, Category = "SaveGameData")
	int32 HighScore;

	UPROPERTY(EditAnywhere, Category = "SaveGameData")
	bool isEmperorUnlocked;

	UPROPERTY(EditAnywhere, Category = "SaveGameData")
	bool isStrengthUnlocked;
};
