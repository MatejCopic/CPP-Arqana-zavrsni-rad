// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Player/StrengthPlayerCharacter.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Arqana/Weapon/SpellbookWeapon.h"


AStrengthPlayerCharacter::AStrengthPlayerCharacter()
{
	health = 100.0f;
	strength = 1.75f;
	crit = 0.1f;
	dexterity = 1.0f;

	WeaponClass = ASpellbookWeapon::StaticClass();
}

void AStrengthPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	AttachWeapon(WeaponClass);
}

void AStrengthPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AStrengthPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAction("SpecialAbility", IE_Pressed, this, &AStrengthPlayerCharacter::SpecialAbility);
}

void AStrengthPlayerCharacter::SpecialAbility()
{
	if (isAbilityCooldown)
	{
		return;
	}

	TrueStrength = strength;
	TrueWalkSpeed = GetCharacterMovement()->MaxWalkSpeed;

	strength *= 2.0f;
	GetCharacterMovement()->MaxWalkSpeed *= 0.5f;

	isAbilityCooldown = true;
	
	GetWorld()->GetTimerManager().SetTimer(TimeHandle, this, &AStrengthPlayerCharacter::RemoveAbilityEffects, 5.0f, false);
	GetWorld()->GetTimerManager().SetTimer(AbilityCooldownTimerHandle, this, &APlayerCharacter::ResetAbilityCooldown, abilityCooldown, false);
}

void AStrengthPlayerCharacter::RemoveAbilityEffects()
{
	strength = TrueStrength;
	GetCharacterMovement()->MaxWalkSpeed = TrueWalkSpeed;
}