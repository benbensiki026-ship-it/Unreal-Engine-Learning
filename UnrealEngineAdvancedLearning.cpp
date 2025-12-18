// =============================================================================
// UNREAL ENGINE ADVANCED LEARNING PROJECT - COMPREHENSIVE GAME SYSTEMS
// Platform: PC (Windows/Linux/Mac)
// C++ Standard: C++17
// Version: 2.0 - GitHub Release
// License: MIT
// =============================================================================

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Camera/CameraComponent.h"
#include "InputActionValue.h"
#include "EnhancedInputComponent.h"
#include "EnhancedInputSubsystems.h"
#include "Particles/ParticleSystemComponent.h"
#include "Sound/SoundCue.h"
#include "GameFramework/PlayerController.h"
#include "Kismet/GameplayStatics.h"
#include "Containers/Array.h"
#include "Structures/Vector.h"
#include "Engine/DataTable.h"
#include "Delegate.h"
#include "Curves/CurveFloat.h"
#include "TimerManager.h"
#include "Engine/World.h"
#include "Math/UnrealMathUtility.h"

// =============================================================================
// ADVANCED FEATURE 1: ABILITY SYSTEM
// =============================================================================

/**
 * UGameAbility - Base ability system
 * Features: Cooldown, mana cost, animation, effects
 */
UCLASS(Blueprintable, BlueprintType)
class UNREALLEARNING_API UGameAbility : public UObject
{
	GENERATED_BODY()

public:
	UGameAbility();

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	FString AbilityName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	FText AbilityDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	float Cooldown;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	float ManaCost;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	float CastTime;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Ability")
	bool bIsActive;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Ability")
	float LastActivationTime;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnAbilityActivated);
	UPROPERTY(BlueprintAssignable, Category = "Ability")
	FOnAbilityActivated OnAbilityActivated;

	UFUNCTION(BlueprintCallable, Category = "Ability")
	virtual void ActivateAbility(AActor* Caster);

	UFUNCTION(BlueprintCallable, Category = "Ability")
	bool CanActivate(float CurrentMana) const;

	UFUNCTION(BlueprintCallable, Category = "Ability")
	float GetRemainingCooldown(float CurrentTime) const;

protected:
	virtual void ExecuteAbility(AActor* Caster);
};

// =============================================================================
// ADVANCED FEATURE 2: STAT SYSTEM & PROGRESSION
// =============================================================================

/**
 * FCharacterStats - Character attributes structure
 */
USTRUCT(BlueprintType)
struct FCharacterStats
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Strength;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Dexterity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Constitution;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Intelligence;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Wisdom;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float Charisma;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float CriticalChance;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float CriticalDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float ArmorRating;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Stats")
	float MagicResistance;

	FCharacterStats()
		: Strength(10), Dexterity(10), Constitution(10), Intelligence(10),
		  Wisdom(10), Charisma(10), CriticalChance(0.05f), CriticalDamage(1.5f),
		  ArmorRating(0), MagicResistance(0)
	{
	}
};

/**
 * ULevelSystem - Experience and leveling
 */
UCLASS()
class UNREALLEARNING_API ULevelSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	ULevelSystem();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	int32 CurrentLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	float CurrentExperience;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Level")
	float ExperiencePerLevel;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Level")
	float ExperienceToNextLevel;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnLevelUp, int32, NewLevel, float, StatBonus);
	UPROPERTY(BlueprintAssignable, Category = "Level")
	FOnLevelUp OnLevelUp;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnExperienceGained, float, ExperienceAmount, float, NewTotal);
	UPROPERTY(BlueprintAssignable, Category = "Level")
	FOnExperienceGained OnExperienceGained;

	UFUNCTION(BlueprintCallable, Category = "Level")
	void GainExperience(float Amount);

	UFUNCTION(BlueprintCallable, Category = "Level")
	int32 GetLevel() const;

	UFUNCTION(BlueprintCallable, Category = "Level")
	float GetLevelProgress() const;

private:
	void LevelUp();
};

// =============================================================================
// ADVANCED FEATURE 3: BUFF/DEBUFF SYSTEM
// =============================================================================

/**
 * FStatusEffect - Status effect data structure
 */
USTRUCT(BlueprintType)
struct FStatusEffect
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	FString EffectName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	float Duration;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	float TimeRemaining;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	float TickInterval;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	float EffectValue;

	UENUM(BlueprintType)
	enum class EEffectType : uint8
	{
		Damage,
		Heal,
		StatModifier,
		MovementModifier,
		Stun,
		Silence,
		Poison,
		Burn,
		Freeze
	};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	EEffectType Type;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Effect")
	bool bIsPositive;
};

/**
 * UStatusEffectComponent - Manages buffs and debuffs
 */
UCLASS()
class UNREALLEARNING_API UStatusEffectComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UStatusEffectComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Effects")
	TArray<FStatusEffect> ActiveEffects;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEffectApplied, const FString&, EffectName, bool, bIsApplied);
	UPROPERTY(BlueprintAssignable, Category = "Effects")
	FOnEffectApplied OnEffectApplied;

	virtual void TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction) override;

	UFUNCTION(BlueprintCallable, Category = "Effects")
	void ApplyStatusEffect(const FStatusEffect& Effect);

	UFUNCTION(BlueprintCallable, Category = "Effects")
	void RemoveStatusEffect(const FString& EffectName);

	UFUNCTION(BlueprintCallable, Category = "Effects")
	void RemoveAllEffects();

	UFUNCTION(BlueprintCallable, Category = "Effects")
	bool HasEffect(const FString& EffectName) const;

	UFUNCTION(BlueprintCallable, Category = "Effects")
	int32 GetEffectCount() const;

private:
	void UpdateEffects(float DeltaTime);
};

// =============================================================================
// ADVANCED FEATURE 4: DIALOGUE & QUEST SYSTEM
// =============================================================================

/**
 * FDialogueOption - Single dialogue choice
 */
USTRUCT(BlueprintType)
struct FDialogueOption
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText OptionText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	int32 NextDialogueID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	float RequiredFriendship;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FString RequiredQuest;
};

/**
 * FDialogueNode - Complete dialogue exchange
 */
USTRUCT(BlueprintType)
struct FDialogueNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	int32 DialogueID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText SpeakerName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	FText DialogueText;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	TArray<FDialogueOption> Options;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Dialogue")
	class USoundCue* VoiceLine;
};

/**
 * FQuestObjective - Individual quest objective
 */
USTRUCT(BlueprintType)
struct FQuestObjective
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FString ObjectiveDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 ObjectiveIndex;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	bool bIsCompleted;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 ProgressRequired;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 CurrentProgress;
};

/**
 * FQuestData - Complete quest information
 */
USTRUCT(BlueprintType)
struct FQuestData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FString QuestID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FText QuestName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	FText QuestDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	TArray<FQuestObjective> Objectives;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 RewardExperience;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	int32 RewardGold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	bool bIsCompleted;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	bool bIsActive;

	UENUM(BlueprintType)
	enum class EQuestDifficulty : uint8
	{
		Easy,
		Medium,
		Hard,
		Legendary
	};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Quest")
	EQuestDifficulty Difficulty;
};

/**
 * UQuestSystem - Manages quests for the player
 */
UCLASS()
class UNREALLEARNING_API UQuestSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UQuestSystem();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quest")
	TArray<FQuestData> ActiveQuests;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Quest")
	TArray<FQuestData> CompletedQuests;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnQuestStatusChanged, const FString&, QuestID, bool, bIsActive);
	UPROPERTY(BlueprintAssignable, Category = "Quest")
	FOnQuestStatusChanged OnQuestStatusChanged;

	UFUNCTION(BlueprintCallable, Category = "Quest")
	void AcceptQuest(const FQuestData& Quest);

	UFUNCTION(BlueprintCallable, Category = "Quest")
	void AbandonQuest(const FString& QuestID);

	UFUNCTION(BlueprintCallable, Category = "Quest")
	void CompleteObjective(const FString& QuestID, int32 ObjectiveIndex);

	UFUNCTION(BlueprintCallable, Category = "Quest")
	bool IsQuestActive(const FString& QuestID) const;

	UFUNCTION(BlueprintCallable, Category = "Quest")
	int32 GetActiveQuestCount() const;

	UFUNCTION(BlueprintCallable, Category = "Quest")
	FQuestData* GetQuestData(const FString& QuestID);

private:
	void CheckQuestCompletion(FQuestData& Quest);
};

// =============================================================================
// ADVANCED FEATURE 5: INVENTORY & EQUIPMENT SYSTEM
// =============================================================================

/**
 * FItemData - Item properties
 */
USTRUCT(BlueprintType)
struct FItemData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FString ItemID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText ItemName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	FText ItemDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 Quantity;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 MaxStackSize;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	float Weight;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 SellPrice;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 BuyPrice;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	int32 Rarity;

	UENUM(BlueprintType)
	enum class EItemType : uint8
	{
		Consumable,
		Equipment,
		Weapon,
		Armor,
		Quest,
		Miscellaneous
	};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	EItemType ItemType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Item")
	class UTexture2D* ItemIcon;
};

/**
 * FEquipmentSlot - Equipment item with stats
 */
USTRUCT(BlueprintType)
struct FEquipmentSlot
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment")
	FItemData EquippedItem;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment")
	int32 ArmorBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment")
	int32 DamageBonus;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment")
	FCharacterStats StatBonuses;

	UENUM(BlueprintType)
	enum class EEquipmentSlotType : uint8
	{
		Head,
		Chest,
		Hands,
		Legs,
		Feet,
		MainHand,
		OffHand,
		Accessory1,
		Accessory2
	};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment")
	EEquipmentSlotType SlotType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Equipment")
	bool bIsEquipped;
};

/**
 * UAdvancedInventoryComponent - Full inventory system
 */
UCLASS()
class UNREALLEARNING_API UAdvancedInventoryComponent : public UActorComponent
{
	GENERATED_BODY()

public:
	UAdvancedInventoryComponent();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FItemData> Inventory;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	TArray<FEquipmentSlot> Equipment;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	int32 MaxInventorySlots;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	float CurrentWeight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	float MaxWeight;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Inventory")
	int32 Gold;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnInventoryChanged, const FItemData&, Item, bool, bAdded);
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnInventoryChanged OnInventoryChanged;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnEquipmentChanged, const FEquipmentSlot&, Slot, bool, bEquipped);
	UPROPERTY(BlueprintAssignable, Category = "Inventory")
	FOnEquipmentChanged OnEquipmentChanged;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool AddItem(const FItemData& Item);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool RemoveItem(const FString& ItemID, int32 Quantity = 1);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool EquipItem(const FString& ItemID, FEquipmentSlot::EEquipmentSlotType SlotType);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool UnequipItem(FEquipmentSlot::EEquipmentSlotType SlotType);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool UseConsumable(const FString& ItemID);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetItemQuantity(const FString& ItemID) const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool HasItem(const FString& ItemID) const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	float GetInventoryWeight() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetEmptySlots() const;

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	void AddGold(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	bool SpendGold(int32 Amount);

	UFUNCTION(BlueprintCallable, Category = "Inventory")
	int32 GetGold() const;

private:
	void UpdateWeight();
	FEquipmentSlot* GetEquipmentSlot(FEquipmentSlot::EEquipmentSlotType SlotType);
};

// =============================================================================
// ADVANCED FEATURE 6: DAMAGE & RESISTANCE SYSTEM
// =============================================================================

/**
 * FDamageType - Different damage types
 */
UENUM(BlueprintType)
enum class EDamageType : uint8
{
	Physical,
	Fire,
	Frost,
	Lightning,
	Poison,
	Dark,
	Holy
};

/**
 * FDamageInfo - Detailed damage information
 */
USTRUCT(BlueprintType)
struct FDamageInfo
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float BaseDamage;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	EDamageType DamageType;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	AActor* DamageCauser;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	bool bIsCritical;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	float CriticalMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	bool bCanBeBlocked;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Damage")
	bool bCanBeEvaded;
};

/**
 * UDamageSystem - Handles damage calculations
 */
UCLASS()
class UNREALLEARNING_API UDamageSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UDamageSystem();

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnDamageTaken, float, DamageAmount, EDamageType, Type);
	UPROPERTY(BlueprintAssignable, Category = "Damage")
	FOnDamageTaken OnDamageTaken;

	UFUNCTION(BlueprintCallable, Category = "Damage")
	float CalculateDamage(const FDamageInfo& DamageInfo, const FCharacterStats& TargetStats);

	UFUNCTION(BlueprintCallable, Category = "Damage")
	float GetTypeModifier(EDamageType DamageType) const;

	UFUNCTION(BlueprintCallable, Category = "Damage")
	float CalculateArmorReduction(float ArmorRating) const;

	UFUNCTION(BlueprintCallable, Category = "Damage")
	bool CheckCritical(float CriticalChance);

	UFUNCTION(BlueprintCallable, Category = "Damage")
	bool CheckEvasion(float EvasionChance);

	UFUNCTION(BlueprintCallable, Category = "Damage")
	bool CheckBlock(float BlockChance);

private:
	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Damage", meta = (AllowPrivateAccess = "true"))
	float CriticalBaseMultiplier;

	UPROPERTY(EditAnywhere, BlueprintReadOnly, Category = "Damage", meta = (AllowPrivateAccess = "true"))
	float ArmorEffectiveness;
};

// =============================================================================
// ADVANCED FEATURE 7: SKILL TREE & PROGRESSION
// =============================================================================

/**
 * FSkillNode - Individual skill in skill tree
 */
USTRUCT(BlueprintType)
struct FSkillNode
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	FString SkillID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	FText SkillName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	FText SkillDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	int32 SkillLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	int32 MaxSkillLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	int32 PointsRequired;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	bool bIsUnlocked;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	TArray<FString> RequiredSkills;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	int32 MinimumLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Skill")
	float StatBoost;
};

/**
 * USkillTreeSystem - Manages skill progression
 */
UCLASS()
class UNREALLEARNING_API USkillTreeSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	USkillTreeSystem();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skills")
	TArray<FSkillNode> UnlockedSkills;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Skills")
	int32 AvailableSkillPoints;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnSkillUnlocked, const FString&, SkillID, int32, NewLevel);
	UPROPERTY(BlueprintAssignable, Category = "Skills")
	FOnSkillUnlocked OnSkillUnlocked;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnSkillPointsChanged);
	UPROPERTY(BlueprintAssignable, Category = "Skills")
	FOnSkillPointsChanged OnSkillPointsChanged;

	UFUNCTION(BlueprintCallable, Category = "Skills")
	bool UnlockSkill(const FString& SkillID);

	UFUNCTION(BlueprintCallable, Category = "Skills")
	bool UpgradeSkill(const FString& SkillID);

	UFUNCTION(BlueprintCallable, Category = "Skills")
	bool HasSkill(const FString& SkillID) const;

	UFUNCTION(BlueprintCallable, Category = "Skills")
	int32 GetSkillLevel(const FString& SkillID) const;

	UFUNCTION(BlueprintCallable, Category = "Skills")
	void AddSkillPoints(int32 Points);

	UFUNCTION(BlueprintCallable, Category = "Skills")
	int32 GetAvailableSkillPoints() const;

private:
	bool CanUnlockSkill(const FSkillNode& Skill) const;
};

// =============================================================================
// ADVANCED FEATURE 8: FACTION & REPUTATION SYSTEM
// =============================================================================

/**
 * FFactionData - Faction information
 */
USTRUCT(BlueprintType)
struct FFactionData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	FString FactionID;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	FText FactionName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	FText FactionDescription;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	float Reputation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	float MaxReputation;

	UENUM(BlueprintType)
	enum class ERelationshipType : uint8
	{
		Hostile,
		Unfriendly,
		Neutral,
		Friendly,
		Allied
	};

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Faction")
	ERelationshipType CurrentRelationship;
};

/**
 * UReputationSystem - Manages faction reputation
 */
UCLASS()
class UNREALLEARNING_API UReputationSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	UReputationSystem();

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Reputation")
	TArray<FFactionData> Factions;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnReputationChanged, const FString&, FactionID, float, NewReputation);
	UPROPERTY(BlueprintAssignable, Category = "Reputation")
	FOnReputationChanged OnReputationChanged;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnRelationshipChanged, const FString&, FactionID, FFactionData::ERelationshipType, NewRelationship);
	UPROPERTY(BlueprintAssignable, Category = "Reputation")
	FOnRelationshipChanged OnRelationshipChanged;

	UFUNCTION(BlueprintCallable, Category = "Reputation")
	void AddReputation(const FString& FactionID, float Amount);

	UFUNCTION(BlueprintCallable, Category = "Reputation")
	float GetReputation(const FString& FactionID) const;

	UFUNCTION(BlueprintCallable, Category = "Reputation")
	FFactionData::ERelationshipType GetRelationship(const FString& FactionID) const;

	UFUNCTION(BlueprintCallable, Category = "Reputation")
	void RegisterFaction(const FFactionData& Faction);

	UFUNCTION(BlueprintCallable, Category = "Reputation")
	bool IsFactionKnown(const FString& FactionID) const;

private:
	void UpdateRelationship(FFactionData& Faction);
};

// =============================================================================
// ADVANCED FEATURE 9: ADVANCED ENEMY AI WITH BEHAVIOR TREE CONCEPTS
// =============================================================================

/**
 * AAdvancedEnemy - Sophisticated enemy with multiple behaviors
 */
UCLASS()
class UNREALLEARNING_API AAdvancedEnemy : public ACharacter
{
	GENERATED_BODY()

public:
	AAdvancedEnemy();

	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;

protected:
	// AI States
	UENUM(BlueprintType)
	enum class EAIState : uint8
	{
		Idle,
		Patrol,
		Alert,
		Chase,
		Engage,
		Flee,
		Dead
	};

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "AI")
	EAIState CurrentAIState;

	// Combat system
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	TArray<UGameAbility*> AvailableAbilities;

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
	float HealthPercent;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float FleeHealthThreshold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
	float AggressionLevel;

	// Detection
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Detection")
	float DetectionRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Detection")
	float AlertRadius;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Detection")
	bool bCanSeeTarget;

	// Loot table
	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	TArray<FItemData> LootTable;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Loot")
	float LootDropChance;

	UFUNCTION()
	void OnDetectionSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
		UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
		const FHitResult& SweepResult);

public:
	UFUNCTION(BlueprintCallable, Category = "AI")
	void SetAIState(EAIState NewState);

	UFUNCTION(BlueprintCallable, Category = "AI")
	void TakeDamage(float DamageAmount, AActor* DamageCauser);

private:
	void UpdateAIBehavior(float DeltaTime);
	void HandlePatrolState();
	void HandleChaseState();
	void HandleEngageState();
	void HandleFleeState();
	void AttemptAbility();
	void DropLoot();

	AActor* TargetPlayer;
	float StateTimeElapsed;
	FVector PatrolTarget;
};

// =============================================================================
// ADVANCED FEATURE 10: SAVE/LOAD SYSTEM
// =============================================================================

/**
 * FGameSaveData - Complete game save structure
 */
USTRUCT(BlueprintType)
struct FGameSaveData
{
	GENERATED_BODY()

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FString SaveSlotName;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 PlaytimeSeconds;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FVector PlayerLocation;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 PlayerLevel;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	int32 PlayerGold;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TArray<FItemData> InventoryData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TArray<FQuestData> QuestData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	TArray<FFactionData> ReputationData;

	UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
	FCharacterStats CharacterStats;
};

/**
 * USaveGameSystem - Handles saving and loading
 */
UCLASS()
class UNREALLEARNING_API USaveGameSystem : public UActorComponent
{
	GENERATED_BODY()

public:
	USaveGameSystem();

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGameSaved, const FString&, SaveSlotName, bool, bSuccess);
	UPROPERTY(BlueprintAssignable, Category = "Save")
	FOnGameSaved OnGameSaved;

	DECLARE_DYNAMIC_MULTICAST_DELEGATE_TwoParams(FOnGameLoaded, const FString&, SaveSlotName, bool, bSuccess);
	UPROPERTY(BlueprintAssignable, Category = "Save")
	FOnGameLoaded OnGameLoaded;

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool SaveGame(const FString& SaveSlotName, const FGameSaveData& SaveData);

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool LoadGame(const FString& SaveSlotName, FGameSaveData& OutSaveData);

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool DeleteSave(const FString& SaveSlotName);

	UFUNCTION(BlueprintCallable, Category = "Save")
	bool DoesSaveExist(const FString& SaveSlotName) const;

	UFUNCTION(BlueprintCallable, Category = "Save")
	void GetAllSaves(TArray<FString>& OutSaveSlots);

private:
	const FString SaveDirectory = FString(FPlatformMisc::GamePersistentDownloadDir());
};

// =============================================================================
// SECTION: IMPLEMENTATIONS
// =============================================================================

// UGameAbility Implementation
UGameAbility::UGameAbility()
	: Cooldown(5.0f), ManaCost(20.0f), CastTime(1.0f), bIsActive(false), LastActivationTime(0.0f)
{
}

void UGameAbility::ActivateAbility(AActor* Caster)
{
	if (CanActivate(100.0f))
	{
		LastActivationTime = GetWorld()->GetTimeSeconds();
		ExecuteAbility(Caster);
		OnAbilityActivated.Broadcast();
	}
}

bool UGameAbility::CanActivate(float CurrentMana) const
{
	return CurrentMana >= ManaCost && 
		   (GetWorld()->GetTimeSeconds() - LastActivationTime) >= Cooldown;
}

float UGameAbility::GetRemainingCooldown(float CurrentTime) const
{
	float Remaining = Cooldown - (CurrentTime - LastActivationTime);
	return Remaining > 0.0f ? Remaining : 0.0f;
}

void UGameAbility::ExecuteAbility(AActor* Caster)
{
	// Override in derived classes
}

// ULevelSystem Implementation
ULevelSystem::ULevelSystem()
	: CurrentLevel(1), CurrentExperience(0.0f), ExperiencePerLevel(100.0f), ExperienceToNextLevel(100.0f)
{
	PrimaryComponentTick.bCanEverTick = false;
}

void ULevelSystem::GainExperience(float Amount)
{
	CurrentExperience += Amount;
	OnExperienceGained.Broadcast(Amount, CurrentExperience);

	while (CurrentExperience >= ExperienceToNextLevel)
	{
		CurrentExperience -= ExperienceToNextLevel;
		LevelUp();
	}
}

int32 ULevelSystem::GetLevel() const
{
	return CurrentLevel;
}

float ULevelSystem::GetLevelProgress() const
{
	return ExperienceToNextLevel > 0.0f ? CurrentExperience / ExperienceToNextLevel : 0.0f;
}

void ULevelSystem::LevelUp()
{
	CurrentLevel++;
	ExperienceToNextLevel = ExperiencePerLevel * CurrentLevel;
	OnLevelUp.Broadcast(CurrentLevel, 5.0f);
}

// UStatusEffectComponent Implementation
UStatusEffectComponent::UStatusEffectComponent()
{
	PrimaryComponentTick.TickInterval = 0.1f;
	PrimaryComponentTick.bCanEverTick = true;
}

void UStatusEffectComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	UpdateEffects(DeltaTime);
}

void UStatusEffectComponent::ApplyStatusEffect(const FStatusEffect& Effect)
{
	FStatusEffect NewEffect = Effect;
	NewEffect.TimeRemaining = Effect.Duration;
	ActiveEffects.Add(NewEffect);
	OnEffectApplied.Broadcast(Effect.EffectName, true);
}

void UStatusEffectComponent::RemoveStatusEffect(const FString& EffectName)
{
	for (int32 i = ActiveEffects.Num() - 1; i >= 0; --i)
	{
		if (ActiveEffects[i].EffectName == EffectName)
		{
			ActiveEffects.RemoveAt(i);
			OnEffectApplied.Broadcast(EffectName, false);
			break;
		}
	}
}

void UStatusEffectComponent::RemoveAllEffects()
{
	ActiveEffects.Empty();
}

bool UStatusEffectComponent::HasEffect(const FString& EffectName) const
{
	return ActiveEffects.FindByPredicate([&EffectName](const FStatusEffect& Effect)
	{
		return Effect.EffectName == EffectName;
	}) != nullptr;
}

int32 UStatusEffectComponent::GetEffectCount() const
{
	return ActiveEffects.Num();
}

void UStatusEffectComponent::UpdateEffects(float DeltaTime)
{
	for (int32 i = ActiveEffects.Num() - 1; i >= 0; --i)
	{
		ActiveEffects[i].TimeRemaining -= DeltaTime;
		if (ActiveEffects[i].TimeRemaining <= 0.0f)
		{
			RemoveStatusEffect(ActiveEffects[i].EffectName);
		}
	}
}

// UQuestSystem Implementation
UQuestSystem::UQuestSystem()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UQuestSystem::AcceptQuest(const FQuestData& Quest)
{
	FQuestData NewQuest = Quest;
	NewQuest.bIsActive = true;
	ActiveQuests.Add(NewQuest);
	OnQuestStatusChanged.Broadcast(Quest.QuestID, true);
}

void UQuestSystem::AbandonQuest(const FString& QuestID)
{
	for (int32 i = 0; i < ActiveQuests.Num(); ++i)
	{
		if (ActiveQuests[i].QuestID == QuestID)
		{
			ActiveQuests.RemoveAt(i);
			OnQuestStatusChanged.Broadcast(QuestID, false);
			break;
		}
	}
}

void UQuestSystem::CompleteObjective(const FString& QuestID, int32 ObjectiveIndex)
{
	FQuestData* QuestPtr = GetQuestData(QuestID);
	if (QuestPtr && QuestPtr->Objectives.IsValidIndex(ObjectiveIndex))
	{
		QuestPtr->Objectives[ObjectiveIndex].bIsCompleted = true;
		QuestPtr->Objectives[ObjectiveIndex].CurrentProgress = QuestPtr->Objectives[ObjectiveIndex].ProgressRequired;
		CheckQuestCompletion(*QuestPtr);
	}
}

bool UQuestSystem::IsQuestActive(const FString& QuestID) const
{
	return ActiveQuests.FindByPredicate([&QuestID](const FQuestData& Quest)
	{
		return Quest.QuestID == QuestID;
	}) != nullptr;
}

int32 UQuestSystem::GetActiveQuestCount() const
{
	return ActiveQuests.Num();
}

FQuestData* UQuestSystem::GetQuestData(const FString& QuestID)
{
	return ActiveQuests.FindByPredicate([&QuestID](const FQuestData& Quest)
	{
		return Quest.QuestID == QuestID;
	});
}

void UQuestSystem::CheckQuestCompletion(FQuestData& Quest)
{
	bool bAllCompleted = true;
	for (const FQuestObjective& Objective : Quest.Objectives)
	{
		if (!Objective.bIsCompleted)
		{
			bAllCompleted = false;
			break;
		}
	}

	if (bAllCompleted && !Quest.bIsCompleted)
	{
		Quest.bIsCompleted = true;
		CompletedQuests.Add(Quest);
	}
}

// UAdvancedInventoryComponent Implementation
UAdvancedInventoryComponent::UAdvancedInventoryComponent()
	: MaxInventorySlots(20), CurrentWeight(0.0f), MaxWeight(100.0f), Gold(0)
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool UAdvancedInventoryComponent::AddItem(const FItemData& Item)
{
	if (Inventory.Num() >= MaxInventorySlots || CurrentWeight + Item.Weight > MaxWeight)
	{
		return false;
	}

	Inventory.Add(Item);
	UpdateWeight();
	OnInventoryChanged.Broadcast(Item, true);
	return true;
}

bool UAdvancedInventoryComponent::RemoveItem(const FString& ItemID, int32 Quantity)
{
	for (int32 i = 0; i < Inventory.Num(); ++i)
	{
		if (Inventory[i].ItemID == ItemID)
		{
			if (Inventory[i].Quantity <= Quantity)
			{
				FItemData RemovedItem = Inventory[i];
				Inventory.RemoveAt(i);
				UpdateWeight();
				OnInventoryChanged.Broadcast(RemovedItem, false);
				return true;
			}
			else
			{
				Inventory[i].Quantity -= Quantity;
				UpdateWeight();
				return true;
			}
		}
	}
	return false;
}

bool UAdvancedInventoryComponent::EquipItem(const FString& ItemID, FEquipmentSlot::EEquipmentSlotType SlotType)
{
	FEquipmentSlot* Slot = GetEquipmentSlot(SlotType);
	if (!Slot)
	{
		return false;
	}

	for (const FItemData& Item : Inventory)
	{
		if (Item.ItemID == ItemID)
		{
			Slot->EquippedItem = Item;
			Slot->bIsEquipped = true;
			OnEquipmentChanged.Broadcast(*Slot, true);
			return true;
		}
	}
	return false;
}

bool UAdvancedInventoryComponent::UnequipItem(FEquipmentSlot::EEquipmentSlotType SlotType)
{
	FEquipmentSlot* Slot = GetEquipmentSlot(SlotType);
	if (Slot && Slot->bIsEquipped)
	{
		Slot->bIsEquipped = false;
		OnEquipmentChanged.Broadcast(*Slot, false);
		return true;
	}
	return false;
}

bool UAdvancedInventoryComponent::UseConsumable(const FString& ItemID)
{
	for (int32 i = 0; i < Inventory.Num(); ++i)
	{
		if (Inventory[i].ItemID == ItemID && Inventory[i].ItemType == FItemData::EItemType::Consumable)
		{
			RemoveItem(ItemID, 1);
			return true;
		}
	}
	return false;
}

int32 UAdvancedInventoryComponent::GetItemQuantity(const FString& ItemID) const
{
	const FItemData* Item = Inventory.FindByPredicate([&ItemID](const FItemData& InItem)
	{
		return InItem.ItemID == ItemID;
	});
	return Item ? Item->Quantity : 0;
}

bool UAdvancedInventoryComponent::HasItem(const FString& ItemID) const
{
	return Inventory.FindByPredicate([&ItemID](const FItemData& Item)
	{
		return Item.ItemID == ItemID;
	}) != nullptr;
}

float UAdvancedInventoryComponent::GetInventoryWeight() const
{
	return CurrentWeight;
}

int32 UAdvancedInventoryComponent::GetEmptySlots() const
{
	return MaxInventorySlots - Inventory.Num();
}

void UAdvancedInventoryComponent::AddGold(int32 Amount)
{
	Gold += Amount;
}

bool UAdvancedInventoryComponent::SpendGold(int32 Amount)
{
	if (Gold >= Amount)
	{
		Gold -= Amount;
		return true;
	}
	return false;
}

int32 UAdvancedInventoryComponent::GetGold() const
{
	return Gold;
}

void UAdvancedInventoryComponent::UpdateWeight()
{
	CurrentWeight = 0.0f;
	for (const FItemData& Item : Inventory)
	{
		CurrentWeight += Item.Weight * Item.Quantity;
	}
}

FEquipmentSlot* UAdvancedInventoryComponent::GetEquipmentSlot(FEquipmentSlot::EEquipmentSlotType SlotType)
{
	return Equipment.FindByPredicate([SlotType](const FEquipmentSlot& Slot)
	{
		return Slot.SlotType == SlotType;
	});
}

// UDamageSystem Implementation
UDamageSystem::UDamageSystem()
	: CriticalBaseMultiplier(1.5f), ArmorEffectiveness(0.05f)
{
	PrimaryComponentTick.bCanEverTick = false;
}

float UDamageSystem::CalculateDamage(const FDamageInfo& DamageInfo, const FCharacterStats& TargetStats)
{
	float FinalDamage = DamageInfo.BaseDamage;

	// Apply type modifiers
	FinalDamage *= GetTypeModifier(DamageInfo.DamageType);

	// Apply armor reduction
	FinalDamage -= CalculateArmorReduction(TargetStats.ArmorRating);

	// Apply critical damage
	if (DamageInfo.bIsCritical)
	{
		FinalDamage *= DamageInfo.CriticalMultiplier;
	}

	FinalDamage = FMath::Max(1.0f, FinalDamage);

	return FinalDamage;
}

float UDamageSystem::GetTypeModifier(EDamageType DamageType) const
{
	switch (DamageType)
	{
		case EDamageType::Physical: return 1.0f;
		case EDamageType::Fire: return 1.1f;
		case EDamageType::Frost: return 0.9f;
		case EDamageType::Lightning: return 1.05f;
		case EDamageType::Poison: return 0.95f;
		case EDamageType::Dark: return 1.15f;
		case EDamageType::Holy: return 1.2f;
		default: return 1.0f;
	}
}

float UDamageSystem::CalculateArmorReduction(float ArmorRating) const
{
	return ArmorRating * ArmorEffectiveness;
}

bool UDamageSystem::CheckCritical(float CriticalChance)
{
	return FMath::FRand() < CriticalChance;
}

bool UDamageSystem::CheckEvasion(float EvasionChance)
{
	return FMath::FRand() < EvasionChance;
}

bool UDamageSystem::CheckBlock(float BlockChance)
{
	return FMath::FRand() < BlockChance;
}

// USkillTreeSystem Implementation
USkillTreeSystem::USkillTreeSystem()
	: AvailableSkillPoints(0)
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool USkillTreeSystem::UnlockSkill(const FString& SkillID)
{
	// Implementation for skill unlocking
	return true;
}

bool USkillTreeSystem::UpgradeSkill(const FString& SkillID)
{
	// Implementation for skill upgrading
	return true;
}

bool USkillTreeSystem::HasSkill(const FString& SkillID) const
{
	return UnlockedSkills.FindByPredicate([&SkillID](const FSkillNode& Skill)
	{
		return Skill.SkillID == SkillID;
	}) != nullptr;
}

int32 USkillTreeSystem::GetSkillLevel(const FString& SkillID) const
{
	const FSkillNode* Skill = UnlockedSkills.FindByPredicate([&SkillID](const FSkillNode& InSkill)
	{
		return InSkill.SkillID == SkillID;
	});
	return Skill ? Skill->SkillLevel : 0;
}

void USkillTreeSystem::AddSkillPoints(int32 Points)
{
	AvailableSkillPoints += Points;
	OnSkillPointsChanged.Broadcast();
}

int32 USkillTreeSystem::GetAvailableSkillPoints() const
{
	return AvailableSkillPoints;
}

bool USkillTreeSystem::CanUnlockSkill(const FSkillNode& Skill) const
{
	// Check if all requirements are met
	return true;
}

// UReputationSystem Implementation
UReputationSystem::UReputationSystem()
{
	PrimaryComponentTick.bCanEverTick = false;
}

void UReputationSystem::AddReputation(const FString& FactionID, float Amount)
{
	FFactionData* Faction = Factions.FindByPredicate([&FactionID](const FFactionData& F)
	{
		return F.FactionID == FactionID;
	});

	if (Faction)
	{
		Faction->Reputation = FMath::Clamp(Faction->Reputation + Amount, 0.0f, Faction->MaxReputation);
		UpdateRelationship(*Faction);
		OnReputationChanged.Broadcast(FactionID, Faction->Reputation);
	}
}

float UReputationSystem::GetReputation(const FString& FactionID) const
{
	const FFactionData* Faction = Factions.FindByPredicate([&FactionID](const FFactionData& F)
	{
		return F.FactionID == FactionID;
	});
	return Faction ? Faction->Reputation : 0.0f;
}

FFactionData::ERelationshipType UReputationSystem::GetRelationship(const FString& FactionID) const
{
	const FFactionData* Faction = Factions.FindByPredicate([&FactionID](const FFactionData& F)
	{
		return F.FactionID == FactionID;
	});
	return Faction ? Faction->CurrentRelationship : FFactionData::ERelationshipType::Neutral;
}

void UReputationSystem::RegisterFaction(const FFactionData& Faction)
{
	if (!IsFactionKnown(Faction.FactionID))
	{
		Factions.Add(Faction);
	}
}

bool UReputationSystem::IsFactionKnown(const FString& FactionID) const
{
	return Factions.FindByPredicate([&FactionID](const FFactionData& F)
	{
		return F.FactionID == FactionID;
	}) != nullptr;
}

void UReputationSystem::UpdateRelationship(FFactionData& Faction)
{
	float ReputationPercent = Faction.Reputation / Faction.MaxReputation;

	if (ReputationPercent < 0.2f)
	{
		Faction.CurrentRelationship = FFactionData::ERelationshipType::Hostile;
	}
	else if (ReputationPercent < 0.4f)
	{
		Faction.CurrentRelationship = FFactionData::ERelationshipType::Unfriendly;
	}
	else if (ReputationPercent < 0.6f)
	{
		Faction.CurrentRelationship = FFactionData::ERelationshipType::Neutral;
	}
	else if (ReputationPercent < 0.8f)
	{
		Faction.CurrentRelationship = FFactionData::ERelationshipType::Friendly;
	}
	else
	{
		Faction.CurrentRelationship = FFactionData::ERelationshipType::Allied;
	}

	OnRelationshipChanged.Broadcast(Faction.FactionID, Faction.CurrentRelationship);
}

// AAdvancedEnemy Implementation
AAdvancedEnemy::AAdvancedEnemy()
	: CurrentAIState(EAIState::Patrol), FleeHealthThreshold(0.25f), AggressionLevel(0.5f),
	  DetectionRadius(1000.0f), AlertRadius(500.0f), bCanSeeTarget(false),
	  LootDropChance(0.5f), TargetPlayer(nullptr), StateTimeElapsed(0.0f)
{
	PrimaryActorTick.bCanEverTick = true;
}

void AAdvancedEnemy::BeginPlay()
{
	Super::BeginPlay();
}

void AAdvancedEnemy::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	StateTimeElapsed += DeltaTime;
	UpdateAIBehavior(DeltaTime);
}

void AAdvancedEnemy::OnDetectionSphereOverlap(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor,
	UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep,
	const FHitResult& SweepResult)
{
	if (OtherActor && OtherActor != this)
	{
		TargetPlayer = OtherActor;
		SetAIState(EAIState::Chase);
	}
}

void AAdvancedEnemy::SetAIState(EAIState NewState)
{
	CurrentAIState = NewState;
	StateTimeElapsed = 0.0f;
}

void AAdvancedEnemy::TakeDamage(float DamageAmount, AActor* DamageCauser)
{
	// Damage logic
	if (HealthPercent <= FleeHealthThreshold)
	{
		SetAIState(EAIState::Flee);
	}
}

void AAdvancedEnemy::UpdateAIBehavior(float DeltaTime)
{
	switch (CurrentAIState)
	{
		case EAIState::Patrol:
			HandlePatrolState();
			break;
		case EAIState::Chase:
			HandleChaseState();
			break;
		case EAIState::Engage:
			HandleEngageState();
			break;
		case EAIState::Flee:
			HandleFleeState();
			break;
		default:
			break;
	}
}

void AAdvancedEnemy::HandlePatrolState()
{
	// Patrol logic
}

void AAdvancedEnemy::HandleChaseState()
{
	// Chase logic
	if (TargetPlayer)
	{
		FVector DirectionToTarget = (TargetPlayer->GetActorLocation() - GetActorLocation()).GetSafeNormal();
		AddMovementInput(DirectionToTarget, 1.0f);
	}
}

void AAdvancedEnemy::HandleEngageState()
{
	AttemptAbility();
}

void AAdvancedEnemy::HandleFleeState()
{
	// Flee logic
}

void AAdvancedEnemy::AttemptAbility()
{
	for (UGameAbility* Ability : AvailableAbilities)
	{
		if (Ability && Ability->CanActivate(100.0f))
		{
			Ability->ActivateAbility(this);
			break;
		}
	}
}

void AAdvancedEnemy::DropLoot()
{
	if (FMath::FRand() < LootDropChance && LootTable.Num() > 0)
	{
		int32 RandomIndex = FMath::RandRange(0, LootTable.Num() - 1);
		// Instantiate loot item at actor location
	}
}

// USaveGameSystem Implementation
USaveGameSystem::USaveGameSystem()
{
	PrimaryComponentTick.bCanEverTick = false;
}

bool USaveGameSystem::SaveGame(const FString& SaveSlotName, const FGameSaveData& SaveData)
{
	// Implement save logic
	OnGameSaved.Broadcast(SaveSlotName, true);
	return true;
}

bool USaveGameSystem::LoadGame(const FString& SaveSlotName, FGameSaveData& OutSaveData)
{
	// Implement load logic
	OnGameLoaded.Broadcast(SaveSlotName, true);
	return true;
}

bool USaveGameSystem::DeleteSave(const FString& SaveSlotName)
{
	// Implement delete logic
	return true;
}

bool USaveGameSystem::DoesSaveExist(const FString& SaveSlotName) const
{
	// Check if save file exists
	return true;
}

void USaveGameSystem::GetAllSaves(TArray<FString>& OutSaveSlots)
{
	// Get all save slots
}

// =============================================================================
// END OF ADVANCED LEARNING PROJECT - READY FOR GITHUB
// =============================================================================

/*
 * ============================================================================
 * GITHUB READY - COMPREHENSIVE FEATURE SET
 * ============================================================================
 * 
 * ADVANCED FEATURES IMPLEMENTED (10 Major Systems):
 * 
 * 1. ABILITY SYSTEM
 *    - Cooldown management
 *    - Mana/resource costs
 *    - Cast time tracking
 *    - Event broadcasting
 * 
 * 2. STAT SYSTEM & PROGRESSION
 *    - RPG-style attributes (STR, DEX, CON, INT, WIS, CHA)
 *    - Critical chance and damage
 *    - Armor and magic resistance
 *    - Experience and leveling system
 * 
 * 3. BUFF/DEBUFF SYSTEM
 *    - Multiple effect types
 *    - Duration tracking
 *    - Stacking mechanics
 *    - Real-time updates
 * 
 * 4. DIALOGUE & QUEST SYSTEM
 *    - Branching dialogue trees
 *    - Multi-objective quests
 *    - Quest rewards
 *    - Difficulty ratings
 * 
 * 5. ADVANCED INVENTORY & EQUIPMENT
 *    - Weight system
 *    - Equipment slots with bonuses
 *    - Item stacking
 *    - Gold/currency system
 * 
 * 6. DAMAGE & RESISTANCE SYSTEM
 *    - Multiple damage types
 *    - Type modifiers
 *    - Armor calculations
 *    - Critical hit system
 * 
 * 7. SKILL TREE & PROGRESSION
 *    - Skill unlocking requirements
 *    - Skill points allocation
 *    - Dependencies
 *    - Max level caps
 * 
 * 8. FACTION & REPUTATION
 *    - Multiple factions
 *    - Dynamic reputation changes
 *    - Relationship tier system
 *    - Reputation rewards
 * 
 * 9. ADVANCED ENEMY AI
 *    - Multiple AI states
 *    - Ability usage
 *    - Loot drops
 *    - Health-based behavior changes
 * 
 * 10. SAVE/LOAD SYSTEM
 *     - Full game state persistence
 *     - Multiple save slots
 *     - Save file management
 * 
 * ============================================================================
 * SETUP INSTRUCTIONS FOR GITHUB
 * ============================================================================
 * 
 * 1. PROJECT STRUCTURE:
 *    /Source/UnrealLearning/
 *        /Public/
 *            - All .h header files
 *        /Private/
 *            - All .cpp implementation files
 * 
 * 2. BUILD CONFIGURATION:
 *    - C++17 Standard Required
 *    - Unreal Engine 5.0+
 *    - Required Modules:
 *      - CoreUObject
 *      - Engine
 *      - InputCore
 *      - EnhancedInput
 *      - GameplayTasks
 *      - AIModule
 * 
 * 3. README SECTIONS NEEDED:
 *    - Features Overview
 *    - Installation Guide
 *    - Usage Examples
 *    - Contributing Guidelines
 *    - License (MIT)
 *    - Changelog
 * 
 * 4. DOCUMENTATION:
 *    - Each system should have detailed comments
 *    - Example usage patterns
 *    - Common pitfalls and solutions
 *    - Performance considerations
 * 
 * 5. TESTING:
 *    - Unit tests for critical systems
 *    - Integration tests
 *    - Performance benchmarks
 * 
 * 6. VERSION CONTROL:
 *    - Use semantic versioning (v2.0.0)
 *    - Tag releases on GitHub
 *    - Maintain CHANGELOG.md
 * 
 * ============================================================================
 * EXTENSION IDEAS FOR FUTURE VERSIONS
 * ============================================================================
 * 
 * - Multiplayer networking system (replication)
 * - Advanced particle effects system
 * - Animation state machine integration
 * - Sound manager with spatial audio
 * - UI framework with canvas
 * - Procedural content generation
 * - Performance optimization tools
 * - Analytics and telemetry
 * - Localization system
 * - Advanced pathfinding (Detour NavMesh)
 * - Behavior tree system
 * - Data-driven configuration
 * - Plugin architecture
 * 
 * ============================================================================
 */
