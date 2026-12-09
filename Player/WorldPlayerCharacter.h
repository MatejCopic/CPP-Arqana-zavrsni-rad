// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Arqana/Player/PlayerCharacter.h"
#include "CoreMinimal.h"
#include "WorldPlayerCharacter.generated.h"

UCLASS()
class ARQANA_API AWorldPlayerCharacter : public APlayerCharacter
{
	GENERATED_BODY()
	
public:
	AWorldPlayerCharacter();

protected:
	virtual void BeginPlay() override;

	FTimerHandle TimeHandle;

public:
	virtual void Tick(float DeltaTime) override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	virtual void SpecialAbility() override;
	void ResetTime();

};
