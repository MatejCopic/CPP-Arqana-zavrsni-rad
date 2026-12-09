#include "Arqana/Player/PlayerCharacter.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Arqana/Weapon/SpellbookWeapon.h"
#include <Arqana/GameMode/GameManager.h>
#include "Blueprint/UserWidget.h"

// Sets default values
APlayerCharacter::APlayerCharacter()
{
 	// Set this character to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

	health = 100.0f;
	strength = 1.0f;
	crit = 2.0f;
	critChance = 0.1f;
	dexterity = 1.1f;
	abilityCooldown = 15;
	isAbilityCooldown = false;
	DeathDefiance = false;

	SetupCamera();
	SetupCharacterMesh();
	SetupCharacterMovement();

	static ConstructorHelpers::FClassFinder<UUserWidget> HUDWidgetBPClass(TEXT("/Game/HUD/WB_HUD"));
	if (HUDWidgetBPClass.Class != nullptr)
	{
		HUDWidgetClass = HUDWidgetBPClass.Class;
	}

	static ConstructorHelpers::FClassFinder<UUserWidget> GameOverWidgetBPClass(TEXT("/Game/HUD/WB_GameOver"));
	if (GameOverWidgetBPClass.Class != nullptr)
	{
		GameOverWidgetClass = GameOverWidgetBPClass.Class;
	}
}


void APlayerCharacter::SetupCamera()
{
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Player Camera"));
	Camera->SetupAttachment(RootComponent);
	Camera->bUsePawnControlRotation = true;
	Camera->SetRelativeLocation(FVector(0.0f, 0.0f, 50.0f));
}

void APlayerCharacter::SetupCharacterMesh()
{
	CharacterMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("CharacterMesh"));
	CharacterMesh->SetupAttachment(Camera);

	static ConstructorHelpers::FObjectFinder<USkeletalMesh> CharacterMeshAsset(TEXT("SkeletalMesh'/Game/Meshes/arm.arm'"));
	if (CharacterMeshAsset.Succeeded())
	{
		CharacterMesh->SetSkeletalMesh(CharacterMeshAsset.Object);
	}
	
	CharacterMesh->SetRelativeLocation(FVector(40.0f, 30.0f, -25.0f));
	CharacterMesh->SetRelativeRotation(FRotator(180.0f, 270.0f, 90.0f));
	CharacterMesh->SetRelativeScale3D(FVector(1.0f));
}

void APlayerCharacter::SetupCharacterMovement()
{
	GetCharacterMovement()->MaxWalkSpeed = 800.0f * dexterity;
	JumpMaxCount = 2;
}

void APlayerCharacter::AttachWeapon(TSubclassOf<ABaseWeapon> WeaponClassParam)
{
	if (WeaponClass && GetWorld())
	{
		FActorSpawnParameters SpawnParams;
		SpawnParams.Owner = this;
		SpawnParams.Instigator = GetInstigator();
		Weapon = GetWorld()->SpawnActor<ABaseWeapon>(WeaponClassParam, SpawnParams);

		if (Weapon && CharacterMesh)
		{
			Weapon->AttachToComponent(CharacterMesh, FAttachmentTransformRules::SnapToTargetIncludingScale, TEXT("WeaponSocket"));

			Weapon->GetMeshComponent()->SetRelativeScale3D(FVector(4.0f));
			Weapon->GetMeshComponent()->SetRelativeLocation(FVector(-15.0f, 0.0f, 25.0f));

			Weapon->PlayIdleAnim();
		}
	}
}

// Called when the game starts or when spawned
void APlayerCharacter::BeginPlay()
{
	Super::BeginPlay();

	ShowHUD();
}

// Called every frame
void APlayerCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
}

void APlayerCharacter::ResetAbilityCooldown()
{
	isAbilityCooldown = false;
}

void APlayerCharacter::UseWeapon()
{
	if (Weapon)
	{
		Weapon->UseWeapon();
	}
}

// Called to bind functionality to input
void APlayerCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	PlayerInputComponent->BindAction("Jump", IE_Pressed, this, &ACharacter::Jump);
	PlayerInputComponent->BindAxis("MoveForward", this, &APlayerCharacter::MoveForward);
	PlayerInputComponent->BindAxis("MoveRight", this, &APlayerCharacter::MoveRight);

	PlayerInputComponent->BindAxis("TurnCamera", this, &APlayerCharacter::TurnCamera);
	PlayerInputComponent->BindAxis("LookUp", this, &APlayerCharacter::LookUp);

	//PlayerInputComponent->BindAction("SpecialAbility", IE_Pressed, this, &APlayerCharacter::SpecialAbility);
	PlayerInputComponent->BindAction("UseWeapon", IE_Pressed, this, &APlayerCharacter::UseWeapon);
}

void APlayerCharacter::MoveForward(float InputValue)
{
	FVector ForwardDirection = GetActorForwardVector();
	AddMovementInput(ForwardDirection, InputValue);
}

void APlayerCharacter::MoveRight(float InputValue)
{
	FVector RightDirection = GetActorRightVector();
	AddMovementInput(RightDirection, InputValue);
}

void APlayerCharacter::TurnCamera(float InputValue)
{
	AddControllerYawInput(InputValue);
}

void APlayerCharacter::LookUp(float InputValue)
{
	AddControllerPitchInput(InputValue);
}

void APlayerCharacter::TakeDamage(float DamageAmount)
{
	health -= DamageAmount;
	UE_LOG(LogTemp, Warning, TEXT("-----------------> Health: %f"), health);
	if (health <= 0)
	{
		if (DeathDefiance)
		{
			health += 20.0f;
			DeathDefiance = false;
		}
		else 
		{
			Die();
		}
	}
}

void APlayerCharacter::ApplyEffect(EEffect effect)
{
	switch (effect)
	{
	case EEffect::HealthBuff:
		health += 20.0f;
		break;

	case EEffect::DexterityBuff:
		dexterity *= 1.1f;
		break;

	case EEffect::StrengthBuff:
		strength *= 1.2f;
		break;

	case EEffect::HealthDebuff:
		health -= 10.0f;
		break;

	case EEffect::DexterityDebuff:
		dexterity *= 0.9f;
		break;

	case EEffect::StrengthDebuff:
		strength *= 0.8f;
		break;

	default:
		break;
	}
}

void APlayerCharacter::ShowHUD()
{
	if (HUDWidgetClass != nullptr)
	{
		UUserWidget* HUDWidget = CreateWidget<UUserWidget>(GetWorld(), HUDWidgetClass);
		if (HUDWidget)
		{
			int32 ZOrder = -1;
			HUDWidget->AddToViewport(ZOrder);
		}
	}
}

void APlayerCharacter::Die()
{
	if (GameOverWidgetClass != nullptr)
	{
		UUserWidget* GameOverWidget = CreateWidget<UUserWidget>(GetWorld(), GameOverWidgetClass);
		if (GameOverWidget)
		{
			int32 ZOrder = 3;
			GameOverWidget->AddToViewport(ZOrder);
		}
	}
	//Destroy();
}
