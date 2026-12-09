// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Player/PlayerCharacter.h"
#include "FoolPlayerCharacter.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API AFoolPlayerCharacter : public APlayerCharacter
{
	GENERATED_BODY()
	
public:
	AFoolPlayerCharacter();

protected:
	virtual void BeginPlay() override;

	FTimerHandle TimeHandle;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void SpecialAbility() override;
};
