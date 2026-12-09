// Fill out your copyright notice in the Description page of Project Settings.


#include "Arqana/Weapon/BaseWeapon.h"

// Sets default values
ABaseWeapon::ABaseWeapon()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	power = 10.0f;
	attackSpeed = 1.0f;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	WeaponMesh->SetCollisionResponseToChannel(ECC_Pawn, ECR_Ignore);

}

// Called when the game starts or when spawned
void ABaseWeapon::BeginPlay()
{
	Super::BeginPlay();
	
}

// Called every frame
void ABaseWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ABaseWeapon::PlayIdleAnim()	//
{
	if (IdleAnimation && WeaponMesh)
	{
		WeaponMesh->PlayAnimation(IdleAnimation, true);
	}
}

