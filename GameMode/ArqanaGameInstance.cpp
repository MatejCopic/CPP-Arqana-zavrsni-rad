// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/GameMode/ArqanaGameInstance.h"
#include "Kismet/GameplayStatics.h"
#include "Arqana/GameMode/ArqanaSaveGame.h"

void UArqanaGameInstance::SaveGameData()
{
	UArqanaSaveGame* SaveGameInstance = Cast<UArqanaSaveGame>(UGameplayStatics::CreateSaveGameObject(UArqanaSaveGame::StaticClass()));

	if (SaveGameInstance)
	{
		SaveGameInstance->HighScore = HighScore;
		SaveGameInstance->isEmperorUnlocked = isEmperorUnlocked;
		SaveGameInstance->isStrengthUnlocked = isStrengthUnlocked;

		UGameplayStatics::SaveGameToSlot(SaveGameInstance, TEXT("PlayerSaveSlot"), 0);
	}
}

void UArqanaGameInstance::LoadGameData()
{
	UArqanaSaveGame* LoadGameInstance = Cast<UArqanaSaveGame>(UGameplayStatics::LoadGameFromSlot(TEXT("PlayerSaveSlot"), 0));

	if (LoadGameInstance)
	{
		HighScore = LoadGameInstance->HighScore;
		isEmperorUnlocked = LoadGameInstance->isEmperorUnlocked;
		isStrengthUnlocked = LoadGameInstance->isStrengthUnlocked;
	}
	else
	{
		HighScore = 0;
		isEmperorUnlocked = false;
		isStrengthUnlocked = false;
	}
}