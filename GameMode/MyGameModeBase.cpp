// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/GameMode/MyGameModeBase.h"
#include "Arqana/Player/FoolPlayerCharacter.h"
#include "Arqana/Player/WorldPlayerCharacter.h"
#include "Arqana/Player/EmperorPlayerCharacter.h"
#include "Arqana/Player/StrengthPlayerCharacter.h"
#include "Arqana/HUD/FPSHUD.h"
#include "Arqana/HUD/CharacterSelectionWidget.h"
#include "Kismet/GameplayStatics.h"
#include "Arqana/GameMode/ArqanaGameInstance.h"

AMyGameModeBase::AMyGameModeBase()
{
	DefaultPawnClass = AFoolPlayerCharacter::StaticClass();
    
	FoolClass = AFoolPlayerCharacter::StaticClass();
	WorldClass = AWorldPlayerCharacter::StaticClass();
	EmperorClass = AEmperorPlayerCharacter::StaticClass();
	StrengthClass = AStrengthPlayerCharacter::StaticClass();


	HUDClass = AFPSHUD::StaticClass();
}

void AMyGameModeBase::BeginPlay()
{
    Super::BeginPlay();

	UArqanaGameInstance* GameInstance = Cast<UArqanaGameInstance>(UGameplayStatics::GetGameInstance(this));
	if (GameInstance)
	{
		GameInstance->LoadGameData();
	}
}

void AMyGameModeBase::SpawnPlayerCharacter(int32 CharacterClassID)
{
	UWorld* World = GetWorld();
	if (World)
	{
		APlayerController* PlayerController = UGameplayStatics::GetPlayerController(World, 0);
		if (PlayerController)
		{
			FVector Location = PlayerController->GetPawn()->GetActorLocation();
			FRotator Rotation = PlayerController->GetPawn()->GetActorRotation();

			APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(PlayerController->GetPawn());
			PlayerCharacter->Weapon->Destroy();
			PlayerCharacter->Weapon = nullptr;
			
			PlayerController->GetPawn()->Destroy();

			TSubclassOf<ACharacter> SelectedClass;

			switch (CharacterClassID)
			{
			case FoolID:
				SelectedClass = FoolClass;
				break;
			case WorldID:
				SelectedClass = WorldClass;
				break;
			case EmperorID:
				SelectedClass = EmperorClass;
				break;
			case StrengthID:
				SelectedClass = StrengthClass;
				break;
			default:
				SelectedClass = FoolClass;
				break;
			}

			if (SelectedClass)
			{
				ACharacter* NewPawn = World->SpawnActor<ACharacter>(SelectedClass, Location, Rotation);
				if (NewPawn)
				{
					PlayerController->Possess(NewPawn);
				}
			}
		}
	}
}

void AMyGameModeBase::UpdateScore(int32 NewScore)
{
	UArqanaGameInstance* GameInstance = Cast<UArqanaGameInstance>(UGameplayStatics::GetGameInstance(this));
	if (GameInstance)
	{
		if (NewScore > GameInstance->HighScore)
		{
			GameInstance->HighScore = NewScore;

			if (NewScore >= 100 && !GameInstance->isEmperorUnlocked)
			{
				GameInstance->isEmperorUnlocked = true;
			}

			if (NewScore >= 250 && !GameInstance->isStrengthUnlocked)
			{
				GameInstance->isStrengthUnlocked = true;
			}

			GameInstance->SaveGameData();
		}
	}
}


