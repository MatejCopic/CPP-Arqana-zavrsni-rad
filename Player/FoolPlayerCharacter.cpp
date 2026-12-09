// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Player/FoolPlayerCharacter.h"
#include "Arqana/Weapon/SpellbookWeapon.h"

AFoolPlayerCharacter::AFoolPlayerCharacter()
{
	health = 100.0f;
	strength = 1.0f;
	crit = 0.5f;
	dexterity = 1.0f;

	WeaponClass = ASpellbookWeapon::StaticClass();
}

void AFoolPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	AttachWeapon(WeaponClass);
}

void AFoolPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AFoolPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAction("SpecialAbility", IE_Pressed, this, &AFoolPlayerCharacter::SpecialAbility);
}

void AFoolPlayerCharacter::SpecialAbility()
{
	//-
}
