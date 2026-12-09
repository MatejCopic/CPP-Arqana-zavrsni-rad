// Fill out your copyright notice in the Description page of Project Settings.

#include "Arqana/Weapon/SpellbookWeapon.h"
#include "Arqana/Projectile/WeaponProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Arqana/Player/PlayerCharacter.h"

ASpellbookWeapon::ASpellbookWeapon()
{
	power = 15.0f;
	attackSpeed = 0.5f;
	
	ProjectileClass = AWeaponProjectile::StaticClass();

	SetupWeaponMesh();

	static ConstructorHelpers::FObjectFinder<UAnimationAsset> IdleAnimAsset(TEXT("Animation'/Game/Animations/A_spellbook_idle_Anim.A_spellbook_idle_Anim'"));
	if (IdleAnimAsset.Succeeded())
	{
		IdleAnimation = IdleAnimAsset.Object;
	}
}

void ASpellbookWeapon::BeginPlay()
{
	Super::BeginPlay();

	PlayIdleAnim();	//
}

void ASpellbookWeapon::SetupWeaponMesh()
{
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("SkeletalMesh'/Game/Meshes/spellbook.spellbook'"));
	if (MeshAsset.Succeeded())
	{
		WeaponMesh->SetSkeletalMesh(MeshAsset.Object);
	}
	WeaponMesh->SetupAttachment(RootComponent);
}

void ASpellbookWeapon::UseWeapon()
{
	FVector CameraLocation;
	FRotator CameraRotation;
	GetActorEyesViewPoint(CameraLocation, CameraRotation);

	ProjectileSpawnOffset.Set(100.0f, 0.0f, 0.0f);

	FVector ProjectileSpawnLocation = CameraLocation + FTransform(CameraRotation).TransformVector(ProjectileSpawnOffset);
	FRotator ProjectileSpawnRotation = CameraRotation;

	UWorld* World = GetWorld();
	if (World)
	{
		APlayerCharacter* PlayerCharacter = Cast<APlayerCharacter>(GetOwner());
		if (PlayerCharacter)
		{
			FActorSpawnParameters SpawnParams;
			SpawnParams.Owner = this;
			SpawnParams.Instigator = GetInstigator();

			AWeaponProjectile* Projectile = World->SpawnActor<AWeaponProjectile>(ProjectileClass, ProjectileSpawnLocation, ProjectileSpawnRotation, SpawnParams);
			if (Projectile)
			{
				Projectile->SetDamage(power * PlayerCharacter->GetAttackDamage());
				FVector LaunchDirection = ProjectileSpawnRotation.Vector();
				Projectile->ProjectileMovement->Velocity = LaunchDirection * Projectile->ProjectileMovement->InitialSpeed;
			}
		}
	}
}

