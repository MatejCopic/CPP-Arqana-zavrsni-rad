// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterSelectionWidget.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API UCharacterSelectionWidget : public UUserWidget             //!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!!
{
	GENERATED_BODY()
	

public:
    UFUNCTION(BlueprintCallable, Category = "Character Selection")
    void SelectCharacter(int32 CharacterIndex);

protected:
    virtual void NativeConstruct() override;

private:
    UPROPERTY(EditDefaultsOnly, Category = "Character Selection")
    TArray<TSubclassOf<ACharacter>> CharacterClasses;

    void StartGameWithSelectedCharacter(TSubclassOf<ACharacter> SelectedCharacterClass);
};
