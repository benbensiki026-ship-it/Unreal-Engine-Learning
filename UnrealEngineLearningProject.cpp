// =============================================================================
// UNREAL ENGINE C++17 LEARNING PROJECT - COMPREHENSIVE PRACTICE
// Platform: PC (Windows/Linux/Mac)
// Version: 1.0
// =============================================================================

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "InputActionValue.h"
#include "Particles/ParticleSystemComponent.h"
#include "Sound/SoundCue.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Containers/Array.h"
#include "Structures/Vector.h"

// =============================================================================
// SECTION 1: ACTOR BASE CLASS - LEARNING FUNDAMENTALS
// =============================================================================

/**
 * ALearningGameActor - Base actor class demonstrating:
 * - Actor lifecycle (BeginPlay, Tick, EndPlay)
 * - Component system
 * - Material management
 * - Collision handling
 */
UCLASS()
class UNREALLEARNING_API ALearningGameActor : public AActor
{
	GENERATED_BODY()

public:
	ALearningGameActor();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	virtual void EndPlay(const EEndPlayReason::Type EndPlayReason) override;

protected:
	// Mesh component
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* MeshComponent;

	// Material properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material")
	FLinearColor MeshColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Material")
	float MaterialEmissive;

	// Actor properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actor|Properties")
	float RotationSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actor|Properties")
	bool bRotateActor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Actor|Properties")
	FVector MovementDirection;

	// Health system
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	float CurrentHealth;

	// Events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnHealthChanged, float, NewHealth, float, HealthPercent);
	UPROPERTY(BlueprintAssignable, Category = "Health")
	FOnHealthChanged OnHealthChanged;

public:
	// Health functions
	UFUNCTION(BlueprintCallable, Category = "Health")
	void TakeDamage(float DamageAmount);

	UFUNCTION(BlueprintCallable, Category = "Health")
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Health")
	float GetHealthPercent() const;

	UFUNCTION(BlueprintCallable, Category = "Actor|Movement")
	void SetRotation(bool bShouldRotate, float NewSpeed = 90.0f);

private:
	float ElapsedTime;
};

// =============================================================================
// SECTION 2: CHARACTER CLASS - PLAYER CONTROL & MOVEMENT
// =============================================================================

/**
 * ALearningCharacter - Character class with:
 * - Enhanced input system (C++17)
 * - Sprint mechanics
 * - Jumping and movement
 * - Combat-ready structure
 * - Camera system
 */
UCLASS()
class UNREALLEARNING_API ALearningCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	ALearningCharacter();

	virtual void BeginPlay() override;
	virtual void SetupPlayerInputComponent(class UInputComponent* PlayerInputComponent) override;
	virtual void Tick(float DeltaTime) override;

protected:
	// Camera system
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class USpringArmComponent* CameraBoom;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Camera")
	class UCameraComponent* FollowCamera;

	// Input system properties
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputMappingContext* DefaultMappingContext;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* MoveAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* LookAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* SprintAction;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Input")
	class UInputAction* JumpAction;

	// Movement properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float WalkSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
	float SprintSpeed;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Movement")
	bool bIsSprinting;

	// Health and combat
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float MaxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	float CurrentHealth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackCooldown;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	float LastAttackTime;

	// Stamina system
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float MaxStamina;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Stamina")
	float CurrentStamina;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaDrainRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stamina")
	float StaminaRegenRate;

	// Inventory system
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
	int32 MaxInventorySlots;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<class APickupItem*> Inventory;

	// Events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnCharacterHealthChanged, float, NewHealth, float, HealthPercent);
	UPROPERTY(BlueprintAssignable, Category = "Combat")
	FOnCharacterHealthChanged OnHealthChanged;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnStaminaChanged, float, NewStamina, float, StaminaPercent);
	UPROPERTY(BlueprintAssignable, Category = "Stamina")
	FOnStaminaChanged OnStaminaChanged;

public:
	// Health functions
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void TakeDamage(float DamageAmount);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	void Heal(float HealAmount);

	UFUNCTION(BlueprintCallable, Category = "Combat")
	float GetHealthPercent() const;

	// Stamina functions
	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void DrainStamina(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	void RegenerateStamina();

	UFUNCTION(BlueprintCallable, Category = "Stamina")
	float GetStaminaPercent() const;

	// Combat functions
	UFUNCTION(BlueprintCallable, Category = "Combat")
	void PerformAttack();

	UFUNCTION(BlueprintCallable, Category = "Combat")
	bool CanAttack() const;

	// Inventory functions
	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItemToInventory(class APickupItem* Item);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItemFromInventory(class APickupItem* Item);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetInventoryCount() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	class APickupItem* GetInventoryItem(int32 Index);

	// Getters
	UFUNCTION(BlueprintCallable, Category = "State")
	bool IsSprinting() const;

protected:
	// Input callbacks
	void Move(const FInputActionValue& Value);
	void Look(const FInputActionValue& Value);
	void StartSprint();
	void StopSprint();

private:
	void UpdateStamina(float DeltaTime);
};

// =============================================================================
// SECTION 3: PICKUP ITEM - INVENTORY SYSTEM
// =============================================================================

/**
 * APickupItem - Item system with:
 * - Pickup mechanics
 * - Item properties
 * - Inventory integration
 */
UCLASS()
class UNREALLEARNING_API APickupItem : public AActor
{
	GENERATED_BODY()

public:
	APickupItem();

	virtual void BeginPlay() override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class UStaticMeshComponent* MeshComponent;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* CollisionSphere;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FString ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText ItemDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 ItemValue;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float ItemWeight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Visuals")
	bool bRotateItem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item|Visuals")
	float RotationSpeed;

	// Overlap delegates
	UFUNCTION()
	void OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

public:
	UFUNCTION(BlueprintCallable, Category = "Item")
	virtual void PickUp(AActor* PickupActor);

	UFUNCTION(BlueprintCallable, Category = "Item")
	FString GetItemName() const;

	UFUNCTION(BlueprintCallable, Category = "Item")
	int32 GetItemValue() const;

	virtual void Tick(float DeltaTime) override;

private:
	void RotateItem(float DeltaTime);
};

// =============================================================================
// SECTION 4: ENEMY CLASS - AI BASICS
// =============================================================================

/**
 * AEnemyCharacter - Enemy AI with:
 * - Basic patrol behavior
 * - Detection system
 * - Attack mechanics
 * - Health and damage
 */
UCLASS()
class UNREALLEARNING_API AEnemyCharacter : public ACharacter
{
	GENERATED_BODY()

public:
	AEnemyCharacter();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USphereComponent* DetectionSphere;

	// AI Behavior
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float PatrolSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float ChaseSpeed;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float DetectionRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "AI")
	float StoppingDistance;

	// States
	UENUM(BlueprintType)
	enum class EEnemyState : uint8
	{
		Patrol,
		Chase,
		Attack,
		Idle
	};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	EEnemyState CurrentState;

	// Health
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Health")
	float MaxHealth;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Health")
	float CurrentHealth;

	// Attack
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackCooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AttackRange;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	float LastAttackTime;

	// Target
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Target")
	class AActor* CurrentTarget;

	// Patrol points
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Patrol")
	TArray<FVector> PatrolPoints;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Patrol")
	int32 CurrentPatrolIndex;

	// Overlap detection
	UFUNCTION()
	void OnDetectionSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

	UFUNCTION()
	void OnDetectionSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex);

public:
	UFUNCTION(BlueprintCallable, Category = "Health")
	void TakeDamage(float DamageAmount);

	UFUNCTION(BlueprintCallable, Category = "AI")
	void SetPatrolPoints(const TArray<FVector>& NewPatrolPoints);

	UFUNCTION(BlueprintCallable, Category = "AI")
	float GetHealthPercent() const;

protected:
	void UpdateAI(float DeltaTime);
	void PatrolBehavior();
	void ChaseBehavior();
	void AttackBehavior();
	bool CanAttack() const;
	void PerformAttack();
};

// =============================================================================
// SECTION 5: WEAPON SYSTEM
// =============================================================================

/**
 * AWeapon - Base weapon class with:
 * - Damage system
 * - Fire mechanics
 * - Ammo management
 */
UCLASS()
class UNREALLEARNING_API AWeapon : public AActor
{
	GENERATED_BODY()

public:
	AWeapon();

	virtual void BeginPlay() override;

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components")
	class USkeletalMeshComponent* WeaponMesh;

	// Weapon properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	FString WeaponName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float BaseDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float FireRate;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Weapon")
	float Range;

	// Ammo system
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ammo")
	int32 MaxAmmo;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
	int32 CurrentAmmo;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ammo")
	int32 MagazineSize;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ammo")
	int32 AmmoInMagazine;

	// Fire state
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	float LastFireTime;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "State")
	bool bCanFire;

public:
	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void Fire(FVector FireLocation, FVector FireDirection);

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	void Reload();

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	bool CanFire() const;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	int32 GetCurrentAmmo() const;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	int32 GetMaxAmmo() const;

	UFUNCTION(BlueprintCallable, Category = "Weapon")
	FString GetWeaponName() const;

	virtual void Tick(float DeltaTime) override;

private:
	void UpdateFireState();
};

// =============================================================================
// SECTION 6: GAME MODE - GAME LOGIC & MANAGEMENT
// =============================================================================

/**
 * ALearningGameMode - Game mode with:
 * - Game state management
 * - Player spawning
 * - Game rules
 * - Score/wave system
 */
UCLASS()
class UNREALLEARNING_API ALearningGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	ALearningGameMode();

	virtual void BeginPlay() override;

	// Game state
	UENUM(BlueprintType)
	enum class EGameState : uint8
	{
		Menu,
		Playing,
		Paused,
		GameOver,
		Victory
	};

protected:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	EGameState CurrentGameState;

	// Score system
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Score")
	int32 PlayerScore;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Score")
	int32 CurrentWave;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Score")
	int32 EnemiesDefeated;

	// Game timing
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Game")
	float GameDuration;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Game")
	float ElapsedGameTime;

	// Events
	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnGameStateChanged);
	UPROPERTY(BlueprintAssignable, Category = "Game")
	FOnGameStateChanged OnGameStateChanged;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnScoreChanged, int32, NewScore, int32, Wave);
	UPROPERTY(BlueprintAssignable, Category = "Game")
	FOnScoreChanged OnScoreChanged;

public:
	UFUNCTION(BlueprintCallable, Category = "Game")
	void SetGameState(EGameState NewState);

	UFUNCTION(BlueprintCallable, Category = "Game")
	void AddScore(int32 ScoreAmount);

	UFUNCTION(BlueprintCallable, Category = "Game")
	void ProgressWave();

	UFUNCTION(BlueprintCallable, Category = "Game")
	int32 GetCurrentScore() const;

	UFUNCTION(BlueprintCallable, Category = "Game")
	int32 GetCurrentWave() const;

	UFUNCTION(BlueprintCallable, Category = "Game")
	EGameState GetGameState() const;

	virtual void Tick(float DeltaTime) override;

private:
	void UpdateGameState(float DeltaTime);
};

// =============================================================================
// SECTION 7: HUD & UI CLASS
// =============================================================================

/**
 * ALearningHUD - HUD system with:
 * - Health display
 * - Ammo counter
 * - Score display
 * - Debug information
 */
UCLASS()
class UNREALLEARNING_API ALearningHUD : public AHUD
{
	GENERATED_BODY()

public:
	virtual void DrawHUD() override;

protected:
	// Font
	UPROPERTY()
	class UFont* HUDFont;

	// HUD properties
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	FLinearColor HealthBarColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	FLinearColor AmmoBarColor;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	float BarWidth;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "HUD")
	float BarHeight;

private:
	void DrawHealthBar();
	void DrawAmmoCounter();
	void DrawScore();
	void DrawDebugInfo();
	void DrawCrosshair();
};

// =============================================================================
// SECTION 8: IMPLEMENTATION - ALearningGameActor
// =============================================================================

ALearningGameActor::ALearningGameActor()
	: RotationSpeed(90.0f), bRotateActor(false), MaxHealth(100.0f),
	  CurrentHealth(100.0f), ElapsedTime(0.0f)
{
	PrimaryActorTick.TickInterval = 0.016f; // ~60 FPS
	PrimaryActorTick.bCanEverTick = true;

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	RootComponent = MeshComponent;

	MeshColor = FLinearColor::White;
	MaterialEmissive = 0.0f;
	MovementDirection = FVector::ZeroVector;
}

void ALearningGameActor::BeginPlay()
{
	Super::BeginPlay();
	CurrentHealth = MaxHealth;
}

void ALearningGameActor::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	ElapsedTime += DeltaTime;

	if (bRotateActor)
	{
		FRotator NewRotation = GetActorRotation();
		NewRotation.Yaw += RotationSpeed * DeltaTime;
		SetActorRotation(NewRotation);
	}

	if (!MovementDirection.IsZero())
	{
		FVector NewLocation = GetActorLocation() + MovementDirection * 100.0f * DeltaTime;
		SetActorLocation(NewLocation);
	}
}

void ALearningGameActor::EndPlay(const EEndPlayReason::Type EndPlayReason)
{
	Super::EndPlay(EndPlayReason);
}

void ALearningGameActor::TakeDamage(float DamageAmount)
{
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - DamageAmount);
	OnHealthChanged.Broadcast(CurrentHealth, GetHealthPercent());

	if (CurrentHealth <= 0.0f)
	{
		// Destroy actor when health reaches 0
		Destroy();
	}
}

void ALearningGameActor::Heal(float HealAmount)
{
	CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + HealAmount);
	OnHealthChanged.Broadcast(CurrentHealth, GetHealthPercent());
}

float ALearningGameActor::GetHealthPercent() const
{
	return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
}

void ALearningGameActor::SetRotation(bool bShouldRotate, float NewSpeed)
{
	bRotateActor = bShouldRotate;
	RotationSpeed = NewSpeed;
}

// =============================================================================
// SECTION 9: IMPLEMENTATION - ALearningCharacter
// =============================================================================

ALearningCharacter::ALearningCharacter()
	: WalkSpeed(600.0f), SprintSpeed(1200.0f), bIsSprinting(false),
	  MaxHealth(100.0f), CurrentHealth(100.0f), AttackDamage(25.0f),
	  AttackCooldown(1.0f), LastAttackTime(0.0f), MaxStamina(100.0f),
	  CurrentStamina(100.0f), StaminaDrainRate(30.0f), StaminaRegenRate(20.0f),
	  MaxInventorySlots(20)
{
	PrimaryActorTick.bCanEverTick = true;

	bUseControllerRotationPitch = false;
	bUseControllerRotationYaw = false;
	bUseControllerRotationRoll = false;

	GetCharacterMovement()->bOrientRotationToMovement = true;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
	GetCharacterMovement()->MaxAcceleration = 2048.0f;

	CameraBoom = CreateDefaultSubobject<USpringArmComponent>(TEXT("CameraBoom"));
	CameraBoom->SetupAttachment(RootComponent);
	CameraBoom->TargetArmLength = 400.0f;
	CameraBoom->bUsePawnControlRotation = true;

	FollowCamera = CreateDefaultSubobject<UCameraComponent>(TEXT("FollowCamera"));
	FollowCamera->SetupAttachment(CameraBoom, USpringArmComponent::SocketName);
	FollowCamera->bUsePawnControlRotation = false;

	CurrentHealth = MaxHealth;
	CurrentStamina = MaxStamina;
}

void ALearningCharacter::BeginPlay()
{
	Super::BeginPlay();

	if (APlayerController* PlayerController = Cast<APlayerController>(Controller))
	{
		if (UEnhancedInputLocalPlayerSubsystem* Subsystem =
			PlayerController->GetLocalPlayer()->GetSubsystem<UEnhancedInputLocalPlayerSubsystem>())
		{
			Subsystem->AddMappingContext(DefaultMappingContext, 0);
		}
	}
}

void ALearningCharacter::SetupPlayerInputComponent(UInputComponent* PlayerInputComponent)
{
	Super::SetupPlayerInputComponent(PlayerInputComponent);

	if (UEnhancedInputComponent* EnhancedInputComponent = 
		CastChecked<UEnhancedInputComponent>(PlayerInputComponent))
	{
		// Moving
		if (MoveAction)
		{
			EnhancedInputComponent->BindAction(MoveAction, ETriggerEvent::Triggered, this, &ALearningCharacter::Move);
		}

		// Looking
		if (LookAction)
		{
			EnhancedInputComponent->BindAction(LookAction, ETriggerEvent::Triggered, this, &ALearningCharacter::Look);
		}

		// Sprinting
		if (SprintAction)
		{
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Started, this, &ALearningCharacter::StartSprint);
			EnhancedInputComponent->BindAction(SprintAction, ETriggerEvent::Completed, this, &ALearningCharacter::StopSprint);
		}
	}
}

void ALearningCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateStamina(DeltaTime);
}

void ALearningCharacter::Move(const FInputActionValue& Value)
{
	if (const FVector2D MovementVector = Value.Get<FVector2D>())
	{
		// Move forward
		AddMovementInput(GetActorForwardVector(), MovementVector.Y);

		// Move right
		AddMovementInput(GetActorRightVector(), MovementVector.X);
	}
}

void ALearningCharacter::Look(const FInputActionValue& Value)
{
	if (const FVector2D LookAxisVector = Value.Get<FVector2D>())
	{
		// Add yaw
		AddControllerYawInput(LookAxisVector.X);

		// Add pitch
		AddControllerPitchInput(LookAxisVector.Y);
	}
}

void ALearningCharacter::StartSprint()
{
	if (CurrentStamina > 0.0f)
	{
		bIsSprinting = true;
		GetCharacterMovement()->MaxWalkSpeed = SprintSpeed;
	}
}

void ALearningCharacter::StopSprint()
{
	bIsSprinting = false;
	GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
}

void ALearningCharacter::UpdateStamina(float DeltaTime)
{
	if (bIsSprinting)
	{
		DrainStamina(StaminaDrainRate * DeltaTime);
		if (CurrentStamina <= 0.0f)
		{
			StopSprint();
		}
	}
	else
	{
		RegenerateStamina();
	}
}

void ALearningCharacter::TakeDamage(float DamageAmount)
{
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - DamageAmount);
	OnHealthChanged.Broadcast(CurrentHealth, GetHealthPercent());

	if (CurrentHealth <= 0.0f)
	{
		// Character death logic
	}
}

void ALearningCharacter::Heal(float HealAmount)
{
	CurrentHealth = FMath::Min(MaxHealth, CurrentHealth + HealAmount);
	OnHealthChanged.Broadcast(CurrentHealth, GetHealthPercent());
}

float ALearningCharacter::GetHealthPercent() const
{
	return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
}

void ALearningCharacter::DrainStamina(float Amount)
{
	CurrentStamina = FMath::Max(0.0f, CurrentStamina - Amount);
	OnStaminaChanged.Broadcast(CurrentStamina, GetStaminaPercent());
}

void ALearningCharacter::RegenerateStamina()
{
	CurrentStamina = FMath::Min(MaxStamina, CurrentStamina + StaminaRegenRate * GetWorld()->DeltaTimeSeconds);
	OnStaminaChanged.Broadcast(CurrentStamina, GetStaminaPercent());
}

float ALearningCharacter::GetStaminaPercent() const
{
	return MaxStamina > 0.0f ? CurrentStamina / MaxStamina : 0.0f;
}

void ALearningCharacter::PerformAttack()
{
	if (CanAttack())
	{
		LastAttackTime = GetWorld()->GetTimeSeconds();
		// Attack logic here
	}
}

bool ALearningCharacter::CanAttack() const
{
	return (GetWorld()->GetTimeSeconds() - LastAttackTime) >= AttackCooldown;
}

bool ALearningCharacter::AddItemToInventory(APickupItem* Item)
{
	if (Item && Inventory.Num() < MaxInventorySlots)
	{
		Inventory.Add(Item);
		return true;
	}
	return false;
}

bool ALearningCharacter::RemoveItemFromInventory(APickupItem* Item)
{
	return Inventory.Remove(Item) > 0;
}

int32 ALearningCharacter::GetInventoryCount() const
{
	return Inventory.Num();
}

APickupItem* ALearningCharacter::GetInventoryItem(int32 Index)
{
	return Inventory.IsValidIndex(Index) ? Inventory[Index] : nullptr;
}

bool ALearningCharacter::IsSprinting() const
{
	return bIsSprinting;
}

// =============================================================================
// SECTION 10: IMPLEMENTATION - APickupItem
// =============================================================================

APickupItem::APickupItem()
	: ItemValue(10), ItemWeight(1.0f), bRotateItem(true), RotationSpeed(45.0f)
{
	PrimaryActorTick.bCanEverTick = true;

	RootComponent = CreateDefaultSubobject<USceneComponent>(TEXT("RootScene"));

	MeshComponent = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("MeshComponent"));
	MeshComponent->SetupAttachment(RootComponent);

	CollisionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("CollisionSphere"));
	CollisionSphere->SetupAttachment(MeshComponent);
	CollisionSphere->SetSphereRadius(50.0f);
	CollisionSphere->SetCollisionEnabled(ECC_Pawn);

	ItemName = TEXT("Item");
	ItemDescription = FText::FromString("A pickup item");
}

void APickupItem::BeginPlay()
{
	Super::BeginPlay();

	if (CollisionSphere)
	{
		CollisionSphere->OnComponentBeginOverlap.AddDynamic(this, &APickupItem::OnSphereOverlap);
	}
}

void APickupItem::OnSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (ALearningCharacter* Character = Cast<ALearningCharacter>(OtherActor))
	{
		PickUp(Character);
	}
}

void APickupItem::PickUp(AActor* PickupActor)
{
	if (ALearningCharacter* Character = Cast<ALearningCharacter>(PickupActor))
	{
		if (Character->AddItemToInventory(this))
		{
			Destroy();
		}
	}
}

FString APickupItem::GetItemName() const
{
	return ItemName;
}

int32 APickupItem::GetItemValue() const
{
	return ItemValue;
}

void APickupItem::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (bRotateItem)
	{
		RotateItem(DeltaTime);
	}
}

void APickupItem::RotateItem(float DeltaTime)
{
	FRotator NewRotation = GetActorRotation();
	NewRotation.Yaw += RotationSpeed * DeltaTime;
	SetActorRotation(NewRotation);
}

// =============================================================================
// SECTION 11: IMPLEMENTATION - AEnemyCharacter
// =============================================================================

AEnemyCharacter::AEnemyCharacter()
	: PatrolSpeed(200.0f), ChaseSpeed(600.0f), DetectionRadius(1000.0f),
	  StoppingDistance(100.0f), CurrentState(EEnemyState::Patrol),
	  MaxHealth(50.0f), CurrentHealth(50.0f), AttackDamage(15.0f),
	  AttackCooldown(1.5f), AttackRange(200.0f), LastAttackTime(0.0f),
	  CurrentPatrolIndex(0)
{
	PrimaryActorTick.bCanEverTick = true;

	GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;

	DetectionSphere = CreateDefaultSubobject<USphereComponent>(TEXT("DetectionSphere"));
	DetectionSphere->SetupAttachment(RootComponent);
	DetectionSphere->SetSphereRadius(DetectionRadius);
}

void AEnemyCharacter::BeginPlay()
{
	Super::BeginPlay();

	CurrentHealth = MaxHealth;

	if (DetectionSphere)
	{
		DetectionSphere->OnComponentBeginOverlap.AddDynamic(this, &AEnemyCharacter::OnDetectionSphereOverlap);
		DetectionSphere->OnComponentEndOverlap.AddDynamic(this, &AEnemyCharacter::OnDetectionSphereEndOverlap);
	}
}

void AEnemyCharacter::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateAI(DeltaTime);
}

void AEnemyCharacter::OnDetectionSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (ALearningCharacter* Character = Cast<ALearningCharacter>(OtherActor))
	{
		CurrentTarget = Character;
		CurrentState = EEnemyState::Chase;
	}
}

void AEnemyCharacter::OnDetectionSphereEndOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (OtherActor == CurrentTarget)
	{
		CurrentTarget = nullptr;
		CurrentState = EEnemyState::Patrol;
	}
}

void AEnemyCharacter::UpdateAI(float DeltaTime)
{
	switch (CurrentState)
	{
		case EEnemyState::Patrol:
			PatrolBehavior();
			break;
		case EEnemyState::Chase:
			ChaseBehavior();
			break;
		case EEnemyState::Attack:
			AttackBehavior();
			break;
		case EEnemyState::Idle:
			break;
	}
}

void AEnemyCharacter::PatrolBehavior()
{
	if (PatrolPoints.Num() > 0)
	{
		FVector TargetLocation = PatrolPoints[CurrentPatrolIndex];
		FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal();

		GetCharacterMovement()->MaxWalkSpeed = PatrolSpeed;
		AddMovementInput(Direction, 1.0f);

		if (FVector::Dist(GetActorLocation(), TargetLocation) < StoppingDistance)
		{
			CurrentPatrolIndex = (CurrentPatrolIndex + 1) % PatrolPoints.Num();
		}
	}
}

void AEnemyCharacter::ChaseBehavior()
{
	if (CurrentTarget)
	{
		FVector TargetLocation = CurrentTarget->GetActorLocation();
		float Distance = FVector::Dist(GetActorLocation(), TargetLocation);

		GetCharacterMovement()->MaxWalkSpeed = ChaseSpeed;

		if (Distance > AttackRange)
		{
			FVector Direction = (TargetLocation - GetActorLocation()).GetSafeNormal();
			AddMovementInput(Direction, 1.0f);
			CurrentState = EEnemyState::Chase;
		}
		else
		{
			CurrentState = EEnemyState::Attack;
		}
	}
}

void AEnemyCharacter::AttackBehavior()
{
	if (CanAttack() && CurrentTarget)
	{
		PerformAttack();
	}
}

void AEnemyCharacter::TakeDamage(float DamageAmount)
{
	CurrentHealth = FMath::Max(0.0f, CurrentHealth - DamageAmount);

	if (CurrentHealth <= 0.0f)
	{
		Destroy();
	}
}

void AEnemyCharacter::SetPatrolPoints(const TArray<FVector>& NewPatrolPoints)
{
	PatrolPoints = NewPatrolPoints;
	CurrentPatrolIndex = 0;
}

float AEnemyCharacter::GetHealthPercent() const
{
	return MaxHealth > 0.0f ? CurrentHealth / MaxHealth : 0.0f;
}

bool AEnemyCharacter::CanAttack() const
{
	return (GetWorld()->GetTimeSeconds() - LastAttackTime) >= AttackCooldown;
}

void AEnemyCharacter::PerformAttack()
{
	if (CurrentTarget)
	{
		LastAttackTime = GetWorld()->GetTimeSeconds();

		if (ALearningCharacter* Character = Cast<ALearningCharacter>(CurrentTarget))
		{
			Character->TakeDamage(AttackDamage);
		}
	}
}

// =============================================================================
// SECTION 12: IMPLEMENTATION - AWeapon
// =============================================================================

AWeapon::AWeapon()
	: BaseDamage(25.0f), FireRate(0.1f), Range(5000.0f),
	  MaxAmmo(300), CurrentAmmo(300), MagazineSize(30),
	  AmmoInMagazine(30), LastFireTime(0.0f), bCanFire(true)
{
	PrimaryActorTick.bCanEverTick = true;

	WeaponMesh = CreateDefaultSubobject<USkeletalMeshComponent>(TEXT("WeaponMesh"));
	RootComponent = WeaponMesh;

	WeaponName = TEXT("Rifle");
}

void AWeapon::BeginPlay()
{
	Super::BeginPlay();
}

void AWeapon::Fire(FVector FireLocation, FVector FireDirection)
{
	if (CanFire() && AmmoInMagazine > 0)
	{
		LastFireTime = GetWorld()->GetTimeSeconds();
		AmmoInMagazine--;

		// Perform raycast
		FHitResult HitResult;
		FVector TraceEnd = FireLocation + FireDirection * Range;

		FCollisionQueryParams QueryParams;
		QueryParams.AddIgnoredActor(GetOwner());

		if (GetWorld()->LineTraceSingleByChannel(HitResult, FireLocation, TraceEnd,
			ECC_Pawn, QueryParams))
		{
			if (AActor* HitActor = HitResult.GetActor())
			{
				if (AEnemyCharacter* Enemy = Cast<AEnemyCharacter>(HitActor))
				{
					Enemy->TakeDamage(BaseDamage);
				}
			}
		}
	}
}

void AWeapon::Reload()
{
	int32 AmmoToReload = FMath::Min(CurrentAmmo, MagazineSize);
	AmmoInMagazine = AmmoToReload;
	CurrentAmmo -= AmmoToReload;
}

bool AWeapon::CanFire() const
{
	return bCanFire && (GetWorld()->GetTimeSeconds() - LastFireTime) >= FireRate;
}

int32 AWeapon::GetCurrentAmmo() const
{
	return CurrentAmmo;
}

int32 AWeapon::GetMaxAmmo() const
{
	return MaxAmmo;
}

FString AWeapon::GetWeaponName() const
{
	return WeaponName;
}

void AWeapon::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateFireState();
}

void AWeapon::UpdateFireState()
{
	bCanFire = AmmoInMagazine > 0;
}

// =============================================================================
// SECTION 13: IMPLEMENTATION - ALearningGameMode
// =============================================================================

ALearningGameMode::ALearningGameMode()
	: CurrentGameState(EGameState::Menu), PlayerScore(0), CurrentWave(1),
	  EnemiesDefeated(0), GameDuration(300.0f), ElapsedGameTime(0.0f)
{
	PrimaryActorTick.bCanEverTick = true;
}

void ALearningGameMode::BeginPlay()
{
	Super::BeginPlay();

	CurrentGameState = EGameState::Playing;
}

void ALearningGameMode::SetGameState(EGameState NewState)
{
	if (CurrentGameState != NewState)
	{
		CurrentGameState = NewState;
		OnGameStateChanged.Broadcast();
	}
}

void ALearningGameMode::AddScore(int32 ScoreAmount)
{
	PlayerScore += ScoreAmount;
	OnScoreChanged.Broadcast(PlayerScore, CurrentWave);
}

void ALearningGameMode::ProgressWave()
{
	CurrentWave++;
	OnScoreChanged.Broadcast(PlayerScore, CurrentWave);
}

int32 ALearningGameMode::GetCurrentScore() const
{
	return PlayerScore;
}

int32 ALearningGameMode::GetCurrentWave() const
{
	return CurrentWave;
}

ALearningGameMode::EGameState ALearningGameMode::GetGameState() const
{
	return CurrentGameState;
}

void ALearningGameMode::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	UpdateGameState(DeltaTime);
}

void ALearningGameMode::UpdateGameState(float DeltaTime)
{
	if (CurrentGameState == EGameState::Playing)
	{
		ElapsedGameTime += DeltaTime;

		if (ElapsedGameTime >= GameDuration)
		{
			SetGameState(EGameState::Victory);
		}
	}
}

// =============================================================================
// SECTION 14: IMPLEMENTATION - ALearningHUD
// =============================================================================

void ALearningHUD::DrawHUD()
{
	Super::DrawHUD();

	DrawHealthBar();
	DrawAmmoCounter();
	DrawScore();
	DrawCrosshair();
	DrawDebugInfo();
}

void ALearningHUD::DrawHealthBar()
{
	// Health bar drawing logic
}

void ALearningHUD::DrawAmmoCounter()
{
	// Ammo counter drawing logic
}

void ALearningHUD::DrawScore()
{
	// Score display logic
}

void ALearningHUD::DrawDebugInfo()
{
	// Debug information display
}

void ALearningHUD::DrawCrosshair()
{
	// Crosshair drawing
	FVector2D CenterScreen(Canvas->SizeX / 2.0f, Canvas->SizeY / 2.0f);
	DrawRect(FLinearColor::Green, CenterScreen.X - 5, CenterScreen.Y - 5, 10, 10);
}

// =============================================================================
// END OF UNREAL ENGINE LEARNING PROJECT
// =============================================================================

/*
 * KEY LEARNING POINTS:
 * 
 * 1. ACTOR SYSTEM: ALearningGameActor demonstrates basic actor lifecycle,
 *    components, and tick-based updates.
 * 
 * 2. CHARACTER SYSTEM: ALearningCharacter shows enhanced input handling,
 *    movement systems, and stamina/health management.
 * 
 * 3. INVENTORY: Implementation of a dynamic inventory system using TArray.
 * 
 * 4. AI BASICS: AEnemyCharacter demonstrates simple state machines,
 *    detection, and behavior patterns.
 * 
 * 5. WEAPON SYSTEM: AWeapon shows projectile mechanics, ammo management,
 *    and damage dealing.
 * 
 * 6. GAME MODE: ALearningGameMode manages overall game state, scoring,
 *    and wave progression.
 * 
 * 7. HUD: ALearningHUD demonstrates UI rendering and player feedback.
 * 
 * 8. EVENTS & DELEGATES: Multiple delegate implementations for decoupled
 *    communication between systems.
 * 
 * COMPILATION NOTES:
 * - Ensure C++17 standard is enabled in your project settings
 * - Add these modules to your .Build.cs file:
 *   - CoreUObject
 *   - Engine
 *   - InputCore
 *   - EnhancedInput
 *   - GameplayTasks
 * 
 * EXTENSION IDEAS:
 * - Add particle effects and sound effects
 * - Implement power-up system
 * - Create level progression system
 * - Add melee combat mechanics
 * - Implement AI pathfinding (using behavior trees)
 * - Add inventory UI
 * - Create weapon upgrade system
 * - Implement difficulty settings
 */
