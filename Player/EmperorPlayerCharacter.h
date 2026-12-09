// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Player/PlayerCharacter.h"
#include "EmperorPlayerCharacter.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API AEmperorPlayerCharacter : public APlayerCharacter
{
	GENERATED_BODY()
	
public:
	AEmperorPlayerCharacter();

protected:
	virtual void BeginPlay() override;

	FTimerHandle TimeHandle;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void SpecialAbility() override;
	

};
