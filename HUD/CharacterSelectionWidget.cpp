// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/HUD/CharacterSelectionWidget.h"
#include <Kismet/GameplayStatics.h>
#include "Arqana/GameMode/MyGameModeBase.h"

void UCharacterSelectionWidget::NativeConstruct()
{
	Super::NativeConstruct();
}


void UCharacterSelectionWidget::SelectCharacter(int32 CharacterIndex)
{
    if (CharacterIndex >= 0 && CharacterIndex < CharacterClasses.Num())
    {
        TSubclassOf<ACharacter> SelectedCharacterClass = CharacterClasses[CharacterIndex];
        StartGameWithSelectedCharacter(SelectedCharacterClass);
    }
}

void UCharacterSelectionWidget::StartGameWithSelectedCharacter(TSubclassOf<ACharacter> SelectedCharacterClass)
{
    AMyGameModeBase* GameMode = Cast<AMyGameModeBase>(UGameplayStatics::GetGameMode(this));
    if (GameMode)
    {
       //GameMode->SetDefaultPawnClass(SelectedCharacterClass);
    }

    // Start the game or transition to the main level
}


