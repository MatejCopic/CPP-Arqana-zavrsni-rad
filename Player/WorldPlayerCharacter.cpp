// Fill out your copyright notice in the Description page of Project Settings.

#include "Arqana/Player/WorldPlayerCharacter.h"
#include "Arqana/Weapon/SpellbookWeapon.h"


AWorldPlayerCharacter::AWorldPlayerCharacter()
{
	health = 100.0f;
	strength = 1.0f;
	crit = 1.5f;
	dexterity = 1.0f;

	WeaponClass = ASpellbookWeapon::StaticClass();

}

void AWorldPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();
	
	AttachWeapon(WeaponClass);
}

void AWorldPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void AWorldPlayerCharacter::SpecialAbility()
{
	if (isAbilityCooldown)
	{
		return;
	}

	UWorld* World = GetWorld();
	if (World)
	{
		World->GetWorldSettings()->SetTimeDilation(0.1f);

		CustomTimeDilation = 10.0f;

		GetWorldTimerManager().SetTimer(TimeHandle, this, &AWorldPlayerCharacter::ResetTime, 0.5f, false);
	}

	isAbilityCooldown = true;
	GetWorld()->GetTimerManager().SetTimer(AbilityCooldownTimerHandle, this, &APlayerCharacter::ResetAbilityCooldown, abilityCooldown, false);
}

void AWorldPlayerCharacter::ResetTime()
{
	UWorld* World = GetWorld();
	if (World)
	{
		World->GetWorldSettings()->SetTimeDilation(1.0f);
		CustomTimeDilation = 1.0f;
	}
}

void AWorldPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAction("SpecialAbility", IE_Pressed, this, &AWorldPlayerCharacter::SpecialAbility);
}

