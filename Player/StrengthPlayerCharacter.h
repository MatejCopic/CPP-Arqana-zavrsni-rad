// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Player/PlayerCharacter.h"
#include "StrengthPlayerCharacter.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API AStrengthPlayerCharacter : public APlayerCharacter
{
	GENERATED_BODY()
	

public:
	AStrengthPlayerCharacter();

protected:
	virtual void BeginPlay() override;

	FTimerHandle TimeHandle;

	float TrueStrength;
	float TrueWalkSpeed;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void SpecialAbility() override;
	void RemoveAbilityEffects();

};
