// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "BaseWeapon.generated.h"

UCLASS()
class ARQANA_API ABaseWeapon : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ABaseWeapon();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	float power;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	float attackSpeed;

	UFUNCTION(Category = "Weapon")
	virtual void UseWeapon() PURE_VIRTUAL(ABaseWeapon::UseWeapon,);	//-pv 

	USkeletalMeshComponent* GetMeshComponent() const { return WeaponMesh; }

	void PlayIdleAnim();	//

protected:

	UPROPERTY(EditAnywhere, Category = "Components")
	USkeletalMeshComponent* WeaponMesh;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Animation")
	UAnimationAsset* IdleAnimation;	//


};
