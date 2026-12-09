// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Engine/GameInstance.h"
#include "ArqanaGameInstance.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API UArqanaGameInstance : public UGameInstance
{
	GENERATED_BODY()
	

public:
	UFUNCTION(BlueprintCallable, Category = "SaveGame")
	void SaveGameData();

	UFUNCTION(BlueprintCallable, Category = "SaveGame")
	void LoadGameData();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SaveGame")
	int32 HighScore;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SaveGame")
	bool isEmperorUnlocked;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "SaveGame")
	bool isStrengthUnlocked;
};
