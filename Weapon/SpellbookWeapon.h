// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Arqana/Weapon/BaseWeapon.h"
#include "SpellbookWeapon.generated.h"

/**
 * 
 */
UCLASS()
class ARQANA_API ASpellbookWeapon : public ABaseWeapon
{
	GENERATED_BODY()
	
public:
	ASpellbookWeapon();
	
	virtual void UseWeapon() override;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Projectile")
	FVector ProjectileSpawnOffset;	//-

	UPROPERTY(EditDefaultsOnly, Category = "Projectile")
	TSubclassOf<class AWeaponProjectile> ProjectileClass;

	void BeginPlay() override;

private:
	void SetupWeaponMesh();

};
