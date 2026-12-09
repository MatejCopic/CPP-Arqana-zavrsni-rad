// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Weapon/StaffWeapon.h"
#include "Arqana/Projectile/WeaponProjectile.h"
#include "GameFramework/ProjectileMovementComponent.h"
#include "Arqana/Player/PlayerCharacter.h"


AStaffWeapon::AStaffWeapon()
{
	power = 10.0f;
	attackSpeed = 1.0f;

	ProjectileClass = AWeaponProjectile::StaticClass();

	SetupWeaponMesh();
}

void AStaffWeapon::SetupWeaponMesh()
{
	static ConstructorHelpers::FObjectFinder<USkeletalMesh> MeshAsset(TEXT("SkeletalMesh'/Game/Meshes/staff.staff'"));
	if (MeshAsset.Succeeded())
	{
		WeaponMesh->SetSkeletalMesh(MeshAsset.Object);
	}
	WeaponMesh->SetupAttachment(RootComponent);
}

void AStaffWeapon::UseWeapon()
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
