// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Weapon/BaseWeapon.h"
#include "StaffWeapon.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API AStaffWeapon : public ABaseWeapon
{
	GENERATED_BODY()

public:
	AStaffWeapon();

	virtual void UseWeapon() override;

	UPROPERTY(EditAnywhere, Category = "Projectile")
	FVector ProjectileSpawnOffset;	//--------------------------

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<class AWeaponProjectile> ProjectileClass;

private:
	void SetupWeaponMesh();
};
