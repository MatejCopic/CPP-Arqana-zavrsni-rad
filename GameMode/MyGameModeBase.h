// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Blueprint/UserWidget.h"
#include "MyGameModeBase.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API AMyGameModeBase : public AGameModeBase
{
	GENERATED_BODY()

public:
	AMyGameModeBase();

protected:
	virtual void BeginPlay() override;

public:
	UFUNCTION(BlueprintCallable)
	void SpawnPlayerCharacter(int32 CharacterClassID);

	UFUNCTION(BlueprintCallable, Category = "Score")
	void UpdateScore(int32 NewScore);

private:
	TSubclassOf<ACharacter> FoolClass;
	TSubclassOf<ACharacter> WorldClass;
	TSubclassOf<ACharacter> EmperorClass;
	TSubclassOf<ACharacter> StrengthClass;

	static const int32 FoolID = 1;
	static const int32 WorldID = 2;
	static const int32 EmperorID = 3;
	static const int32 StrengthID = 4;
	
};
