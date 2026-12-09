// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "Arqana/Weapon/BaseWeapon.h"
#include "Arqana/GameMode/GameManager.h"
#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "PlayerCharacter.generated.h"

UCLASS()
class ARQANA_API APlayerCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	APlayerCharacter();

protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;

public:	
	// Called every frame
	virtual void Tick(float DeltaTime) override;

	// Called to bind functionality to input
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;

	UFUNCTION(Category = "Ability")
	virtual void SpecialAbility() PURE_VIRTUAL(APlayerCharacter::SpecialAbility,);

	UFUNCTION(BlueprintCallable)
	void ResetAbilityCooldown();

	UFUNCTION(Category = "Weapon")
	virtual void UseWeapon();

	void AttachWeapon(TSubclassOf<ABaseWeapon> WeaponClassParam);	//---------------

	UFUNCTION(BlueprintCallable)
	void TakeDamage(float DamageAmount);

	float GetAttackDamage() const { return strength; }

	float GetHealth() const { return health; }

	UPROPERTY(EditAnywhere, Category = "Weapon")
	ABaseWeapon* Weapon;

	void ApplyEffect(EEffect effect);

	void ShowHUD();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float crit;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float critChance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float health;
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float strength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float dexterity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	int abilityCooldown;

	UPROPERTY(BlueprintReadWrite, Category = "Ability")
	bool isAbilityCooldown;

	UPROPERTY(BlueprintReadWrite)
	bool DeathDefiance;

protected:

	FTimerHandle AbilityCooldownTimerHandle;

	UPROPERTY(EditAnywhere, Category = "Weapon")
	TSubclassOf<ABaseWeapon> WeaponClass;

	UPROPERTY(EditAnywhere, Category = "Component")
	USkeletalMeshComponent* CharacterMesh;

	UPROPERTY(EditAnywhere, Category = "Camera")
	class UCameraComponent* Camera;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> HUDWidgetClass;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
	TSubclassOf<UUserWidget> GameOverWidgetClass;

	UFUNCTION(Category = "Movement")
	void MoveForward(float InputValue);

	UFUNCTION(Category = "Movement")
	void MoveRight(float InputValue);

	UFUNCTION(Category = "Camera")
	void TurnCamera(float InputValue);

	UFUNCTION(Category = "Camera")
	void LookUp(float InputValue);

	UFUNCTION(BlueprintCallable)
	void Die();

private:

	void SetupCamera();
	void SetupCharacterMesh();
	void SetupCharacterMovement();
};
