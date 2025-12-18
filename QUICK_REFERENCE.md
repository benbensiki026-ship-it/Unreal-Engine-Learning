# Quick Reference Guide

Fast lookup for common tasks and API usage.

## 🚀 Quick Start Commands

```bash
# Clone and setup
git clone https://github.com/yourusername/UnrealEngineLearning.git
cd UnrealEngineLearning
./GenerateProjectFiles.bat (or .sh on Mac/Linux)

# Open in UE5
"C:\Program Files\Epic Games\UE_5.3\Engine\Binaries\Win64\UnrealEditor.exe" UnrealLearning.uproject

# Compile
# In Editor: Tools → Compile
# Or in Visual Studio: F7

# Run
# In Editor: Click Play
# Or packaged: Run .exe from Binaries folder
```

## 📚 System API Quick Reference

### UGameAbility

```cpp
// Check if ability can be used
if (MyAbility->CanActivate(CurrentMana)) {
    MyAbility->ActivateAbility(CasterActor);
}

// Get cooldown status
float Remaining = MyAbility->GetRemainingCooldown(GetWorld()->GetTimeSeconds());
```

**Properties:**
- `float Cooldown` - Cooldown duration in seconds
- `float ManaCost` - Resource cost to activate
- `float CastTime` - Time to cast before effect
- `FOnAbilityActivated OnAbilityActivated` - Event delegate

### ULevelSystem

```cpp
// Gain experience
LevelSystem->GainExperience(100.0f);

// Check level
int32 CurrentLevel = LevelSystem->GetLevel();

// Get progress to next level
float Progress = LevelSystem->GetLevelProgress(); // 0.0 to 1.0
```

**Properties:**
- `int32 CurrentLevel` - Current player level
- `float ExperiencePerLevel` - Base XP needed per level
- `FOnLevelUp OnLevelUp` - Event when leveling up

### UStatusEffectComponent

```cpp
// Apply effect
FStatusEffect Poison;
Poison.EffectName = "Poison";
Poison.Duration = 10.0f;
Poison.Type = FStatusEffect::EEffectType::Poison;
StatusEffectComponent->ApplyStatusEffect(Poison);

// Check effect
if (StatusEffectComponent->HasEffect("Poison")) {
    // Do something
}

// Remove effect
StatusEffectComponent->RemoveStatusEffect("Poison");
```

**Effect Types:**
- `Damage` - Damage over time
- `Heal` - Healing effect
- `StatModifier` - Change attributes
- `MovementModifier` - Speed changes
- `Stun` - Immobilize
- `Silence` - Block abilities
- `Poison` - Damage accumulation
- `Burn` - Damage ticks
- `Freeze` - Slow + stun

### UQuestSystem

```cpp
// Accept quest
FQuestData MyQuest;
MyQuest.QuestID = "quest_001";
MyQuest.QuestName = FText::FromString("Defeat Goblins");
QuestSystem->AcceptQuest(MyQuest);

// Progress quest
QuestSystem->CompleteObjective("quest_001", 0);

// Check quest status
if (QuestSystem->IsQuestActive("quest_001")) {
    // Quest is active
}
```

**Quest Properties:**
- `FString QuestID` - Unique identifier
- `FText QuestName` - Display name
- `TArray<FQuestObjective> Objectives` - Quest steps
- `int32 RewardExperience` - XP reward
- `int32 RewardGold` - Gold reward

### UAdvancedInventoryComponent

```cpp
// Add item
FItemData HealthPotion;
HealthPotion.ItemID = "health_potion_01";
HealthPotion.Quantity = 5;
InventoryComponent->AddItem(HealthPotion);

// Check inventory
if (InventoryComponent->HasItem("health_potion_01")) {
    int32 Count = InventoryComponent->GetItemQuantity("health_potion_01");
}

// Equip item
InventoryComponent->EquipItem("sword_01", FEquipmentSlot::EEquipmentSlotType::MainHand);

// Use consumable
InventoryComponent->UseConsumable("health_potion_01");

// Manage gold
InventoryComponent->AddGold(100);
if (InventoryComponent->SpendGold(50)) {
    // Gold spent successfully
}
```

**Item Types:**
- `Consumable` - One-time use items
- `Equipment` - Armor and accessories
- `Weapon` - Combat items
- `Armor` - Defense items
- `Quest` - Quest items
- `Miscellaneous` - Other items

### UDamageSystem

```cpp
// Calculate damage
FDamageInfo DamageInfo;
DamageInfo.BaseDamage = 25.0f;
DamageInfo.DamageType = EDamageType::Fire;
DamageInfo.bIsCritical = DamageSystem->CheckCritical(0.15f);

float FinalDamage = DamageSystem->CalculateDamage(DamageInfo, TargetStats);

// Check roll
bool bHit = !DamageSystem->CheckEvasion(0.1f);
bool bBlocked = DamageSystem->CheckBlock(0.2f);
```

**Damage Types:**
- `Physical` - 1.0x modifier
- `Fire` - 1.1x modifier
- `Frost` - 0.9x modifier
- `Lightning` - 1.05x modifier
- `Poison` - 0.95x modifier
- `Dark` - 1.15x modifier
- `Holy` - 1.2x modifier

### USkillTreeSystem

```cpp
// Unlock skill
if (SkillSystem->UnlockSkill("fireball")) {
    // Skill unlocked
}

// Upgrade skill
SkillSystem->UpgradeSkill("fireball");

// Check skill
if (SkillSystem->HasSkill("fireball")) {
    int32 Level = SkillSystem->GetSkillLevel("fireball");
}

// Manage points
SkillSystem->AddSkillPoints(3);
int32 Points = SkillSystem->GetAvailableSkillPoints();
```

### UReputationSystem

```cpp
// Register faction
FFactionData DragonSlayers;
DragonSlayers.FactionID = "dragon_slayers";
DragonSlayers.FactionName = FText::FromString("Dragon Slayers");
ReputationSystem->RegisterFaction(DragonSlayers);

// Change reputation
ReputationSystem->AddReputation("dragon_slayers", 50.0f);

// Check relationship
float Rep = ReputationSystem->GetReputation("dragon_slayers");
auto Relationship = ReputationSystem->GetRelationship("dragon_slayers");

// Relationship types
// ERelationshipType::Hostile (0-20%)
// ERelationshipType::Unfriendly (20-40%)
// ERelationshipType::Neutral (40-60%)
// ERelationshipType::Friendly (60-80%)
// ERelationshipType::Allied (80-100%)
```

### AAdvancedEnemy

```cpp
// Set AI state
Enemy->SetAIState(AAdvancedEnemy::EAIState::Chase);

// Handle damage
Enemy->TakeDamage(25.0f, PlayerCharacter);

// Check AI state
if (Enemy->CurrentAIState == AAdvancedEnemy::EAIState::Flee) {
    // Enemy is running away
}
```

**AI States:**
- `Idle` - Waiting
- `Patrol` - Moving around
- `Alert` - Investigating
- `Chase` - Pursuing player
- `Engage` - Fighting player
- `Flee` - Running away
- `Dead` - Defeated

### USaveGameSystem

```cpp
// Create save
FGameSaveData SaveData;
SaveData.SaveSlotName = "save_slot_1";
SaveData.PlaytimeSeconds = 3600;
SaveData.PlayerLevel = 10;
SaveGameSystem->SaveGame("save_slot_1", SaveData);

// Load save
FGameSaveData LoadedData;
if (SaveGameSystem->LoadGame("save_slot_1", LoadedData)) {
    // Game loaded successfully
}

// Check save exists
if (SaveGameSystem->DoesSaveExist("save_slot_1")) {
    // Save file found
}

// Delete save
SaveGameSystem->DeleteSave("save_slot_1");

// List all saves
TArray<FString> SaveSlots;
SaveGameSystem->GetAllSaves(SaveSlots);
for (const FString& Slot : SaveSlots) {
    // Process each save
}
```

## 🎯 Common Patterns

### Creating a Custom Ability

```cpp
class UFireBlastAbility : public UGameAbility
{
    GENERATED_BODY()
    
public:
    UFireBlastAbility();
    
protected:
    virtual void ExecuteAbility(AActor* Caster) override;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float BlastRadius;
    
    UPROPERTY(EditAnywhere, BlueprintReadWrite)
    float BlastDamage;
};
```

### Applying Damage with Types

```cpp
FDamageInfo FireDamage;
FireDamage.BaseDamage = 30.0f;
FireDamage.DamageType = EDamageType::Fire;
FireDamage.DamageCauser = GetOwner();
FireDamage.bCanBeEvaded = true;
FireDamage.bCanBeBlocked = true;

float FinalDamage = DamageSystem->CalculateDamage(FireDamage, TargetStats);
TargetCharacter->TakeDamage(FinalDamage, GetOwner());
```

### Managing Quest Chains

```cpp
// Step 1: Accept quest
FQuestData DefeatGoblins;
DefeatGoblins.QuestID = "goblin_invasion";
DefeatGoblins.Objectives.Add(FQuestObjective{ /*...*/ });
QuestSystem->AcceptQuest(DefeatGoblins);

// Step 2: Progress on enemy defeat
void OnEnemyDefeated(FString EnemyType)
{
    if (EnemyType == "Goblin") {
        QuestSystem->CompleteObjective("goblin_invasion", 0);
    }
}

// Step 3: Verify completion
if (QuestSystem->IsQuestActive("goblin_invasion")) {
    // Still active - not done yet
}
```

### Equipment Management

```cpp
// Equip full set
InventoryComponent->EquipItem("helmet_iron", FEquipmentSlot::EEquipmentSlotType::Head);
InventoryComponent->EquipItem("armor_iron", FEquipmentSlot::EEquipmentSlotType::Chest);
InventoryComponent->EquipItem("sword_iron", FEquipmentSlot::EEquipmentSlotType::MainHand);

// Unequip
InventoryComponent->UnequipItem(FEquipmentSlot::EEquipmentSlotType::MainHand);

// Switch weapons
InventoryComponent->EquipItem("bow_longbow", FEquipmentSlot::EEquipmentSlotType::MainHand);
```

## 📊 Data Structures Quick Reference

### FCharacterStats
```cpp
FCharacterStats Stats;
Stats.Strength = 15;      // STR
Stats.Dexterity = 12;     // DEX
Stats.Constitution = 14;  // CON
Stats.Intelligence = 10;  // INT
Stats.Wisdom = 11;        // WIS
Stats.Charisma = 13;      // CHA
Stats.CriticalChance = 0.1f;      // 10%
Stats.CriticalDamage = 1.5f;      // 150%
Stats.ArmorRating = 10;           // Armor value
Stats.MagicResistance = 5;        // Magic defense
```

### FItemData
```cpp
FItemData Sword;
Sword.ItemID = "sword_steel_01";
Sword.ItemName = FText::FromString("Steel Sword");
Sword.Quantity = 1;
Sword.MaxStackSize = 1;
Sword.Weight = 5.0f;
Sword.SellPrice = 150;
Sword.BuyPrice = 200;
Sword.Rarity = 2; // 0-5, where 5 is legendary
Sword.ItemType = FItemData::EItemType::Weapon;
```

### FQuestData
```cpp
FQuestData NewQuest;
NewQuest.QuestID = "quest_001";
NewQuest.QuestName = FText::FromString("The Lost Amulet");
NewQuest.QuestDescription = FText::FromString("Find the lost amulet...");
NewQuest.RewardExperience = 500;
NewQuest.RewardGold = 250;
NewQuest.Difficulty = FQuestData::EQuestDifficulty::Medium;
```

## 🔗 Event Callbacks

```cpp
// Bind to ability activation
MyAbility->OnAbilityActivated.AddDynamic(this, &AMyCharacter::OnAbilityUsed);

// Bind to level up
LevelSystem->OnLevelUp.AddDynamic(this, &AMyCharacter::OnLevelUp);

// Bind to damage taken
DamageSystem->OnDamageTaken.AddDynamic(this, &AMyCharacter::OnDamageEvent);

// Bind to inventory change
InventoryComponent->OnInventoryChanged.AddDynamic(this, &AMyCharacter::OnInventoryUpdated);

// Bind to quest status
QuestSystem->OnQuestStatusChanged.AddDynamic(this, &AMyCharacter::OnQuestChanged);

// Bind to reputation change
ReputationSystem->OnReputationChanged.AddDynamic(this, &AMyCharacter::OnRepChange);
```

## ⚡ Performance Tips

1. **Use Blueprint-only for UI and simple logic**
   - C++ for systems and core logic
   - Blueprint for configurations and events

2. **Batch Status Effect Updates**
   - They update every 0.1s by default
   - Adjust tick interval for performance

3. **Lazy Load Quests**
   - Only load active quests into memory
   - Archive completed quests

4. **Inventory Optimization**
   - Use weight limits to prevent spam
   - Limit stack sizes for consumables

5. **Damage Calculation**
   - Cache stat lookups when possible
   - Use simplified calcs for UI previews

## 🐛 Debug Tips

```cpp
// Print to screen
if (GEngine) {
    GEngine->AddOnScreenDebugMessage(
        -1,
        5.0f,
        FColor::Green,
        FString::Printf(TEXT("Health: %f"), CurrentHealth)
    );
}

// Log to console
UE_LOG(LogTemp, Warning, TEXT("Quest completed: %s"), *QuestID);

// Check at breakpoint
GetDebugSettings()->Verify();

// Use stat commands in console
stat unit       // Frame time
stat fps        // Frame rate
stat memory     // Memory usage
```

## 📖 Useful Macros

```cpp
// Check ownership
if (IsOwnerValid()) { }

// Convert types safely
if (AActor* ActorPtr = Cast<AActor>(OtherObject)) {
    // Safe to use ActorPtr
}

// Math utilities
float Distance = FVector::Dist(A, B);
FVector Direction = (B - A).GetSafeNormal();
float Angle = FVector::DotProduct(V1, V2);
```

## 🔧 Editor Shortcuts

| Action | Shortcut |
|--------|----------|
| Compile | Ctrl+Alt+F11 |
| Refresh | Ctrl+R |
| Play | Space or Ctrl+P |
| Pause | Ctrl+; |
| Stop | Esc |
| Eject | F2 |
| Find | Ctrl+F |
| Replace | Ctrl+H |
| Save | Ctrl+S |
| Undo | Ctrl+Z |
| Redo | Ctrl+Y |

## 📚 Further Reading

- [Unreal Docs](https://docs.unrealengine.com/)
- [API Reference](https://docs.unrealengine.com/5.3/en-US/API/)
- [Community Wiki](https://unrealengine.com/en-US/community)
- [GitHub Issues](https://github.com/yourusername/UnrealEngineLearning/issues)

---

**Last Updated**: 2024-01-15
**Version**: 2.0.0
