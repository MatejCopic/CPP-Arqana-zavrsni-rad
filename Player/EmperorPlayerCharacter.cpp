// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Player/EmperorPlayerCharacter.h"
#include "Arqana/Weapon/StaffWeapon.h"
#include "Kismet/GameplayStatics.h"
#include "Arqana/Enemy/BaseEnemy.h"

AEmperorPlayerCharacter::AEmperorPlayerCharacter()
{
	health = 100.0f;
	strength = 1.0f;
	crit = 1.0f;
	dexterity = 1.0f;

	WeaponClass = AStaffWeapon::StaticClass();
}

void AEmperorPlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	AttachWeapon(WeaponClass);
	CharacterMesh->SetRelativeRotation(FRotator(110.0f, 270.0f, 90.0f));
	Weapon->SetActorRelativeLocation(FVector(0.0f, -10.0f, 0.0f));	// namisti ode
}

void AEmperorPlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void AEmperorPlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);
	PlayerInputComponent->BindAction("SpecialAbility", IE_Pressed, this, &AEmperorPlayerCharacter::SpecialAbility);
}

void AEmperorPlayerCharacter::SpecialAbility()
{
	if (isAbilityCooldown)
	{
		return;
	}

	const float Damage = 50.0f;
	const float Radius = 1000.0f;

	FVector PlayerLocation = GetActorLocation();

	TArray<AActor*> OverlappingeEnemies;
	FCollisionShape CollisionShape = FCollisionShape::MakeSphere(Radius);

	UGameplayStatics::GetAllActorsOfClass(GetWorld(), ABaseEnemy::StaticClass(), OverlappingeEnemies);

	for (AActor* Actor : OverlappingeEnemies)
	{
		ABaseEnemy* Enemy = Cast<ABaseEnemy>(Actor);
		if (Enemy)
		{
			float DistanceToEnemy = FVector::Dist(PlayerLocation, Enemy->GetActorLocation());
			if (DistanceToEnemy <= Radius)
			{
				Enemy->TakeDamage(Damage);
			}
		}
	}

	isAbilityCooldown = true;
	GetWorld()->GetTimerManager().SetTimer(AbilityCooldownTimerHandle, this, &APlayerCharacter::ResetAbilityCooldown, abilityCooldown, false);
}
