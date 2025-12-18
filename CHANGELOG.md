# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.0.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added
- Multiplayer networking components (planning phase)
- Advanced particle effects system (in development)
- UI framework with Canvas system (in development)

### Changed
- Improved documentation structure
- Enhanced code comments for better clarity

### Planned
- Behavior tree system for enemy AI
- Data-driven configuration system
- Localization framework
- Performance profiling tools

## [2.0.0] - 2024-01-15

### Added
- **Ability System**
  - Cooldown management with GetRemainingCooldown()
  - Mana/resource costs with CanActivate()
  - Cast time tracking
  - Event broadcasting with OnAbilityActivated
  - Blueprint-callable interface for extensibility

- **Stat System & Progression**
  - RPG-style character attributes (STR, DEX, CON, INT, WIS, CHA)
  - Critical chance calculation (default 5%)
  - Critical damage multiplier (default 1.5x)
  - Armor rating with damage reduction
  - Magic resistance tracking
  - Experience and leveling system with OnLevelUp events
  - Level progress tracking with GetLevelProgress()
  - Scaling experience requirements per level

- **Buff/Debuff System**
  - UStatusEffectComponent with 9+ effect types:
    - Damage (damage over time)
    - Heal (healing effects)
    - StatModifier (attribute changes)
    - MovementModifier (speed changes)
    - Stun (immobilization)
    - Silence (ability prevention)
    - Poison (damage accumulation)
    - Burn (damage ticks)
    - Freeze (slow and stun)
  - Duration tracking with automatic removal
  - Real-time effect updates (0.1s tick intervals)
  - Event broadcasting for UI updates
  - Effect stacking support
  - Positive/negative effect classification

- **Dialogue & Quest System**
  - FDialogueNode structure for conversation exchanges
  - Branching dialogue with FDialogueOption
  - Requirements system (friendship levels, quest prerequisites)
  - Voice line support with USoundCue integration
  - FQuestData structure with complete quest information
  - Multi-objective quest support with FQuestObjective
  - Objective progress tracking with CurrentProgress/ProgressRequired
  - Quest rewards (experience and gold)
  - Quest difficulty ratings (Easy, Medium, Hard, Legendary)
  - Active/completed quest tracking
  - OnQuestStatusChanged events

- **Advanced Inventory & Equipment**
  - Weight-based inventory system with MaxWeight limits
  - 9 equipment slots (Head, Chest, Hands, Legs, Feet, MainHand, OffHand, Accessory1, Accessory2)
  - Equipment stat bonuses (Armor, Damage, StatBonuses)
  - Item stacking with MaxStackSize
  - Item rarity system (0-5 rarity levels)
  - Item types (Consumable, Equipment, Weapon, Armor, Quest, Miscellaneous)
  - Gold/currency management with AddGold() and SpendGold()
  - Item icons with Texture2D support
  - Buy/sell prices for commerce systems
  - OnInventoryChanged and OnEquipmentChanged events
  - Real-time weight calculations

- **Damage & Resistance System**
  - 7 damage types:
    - Physical (1.0x modifier)
    - Fire (1.1x modifier)
    - Frost (0.9x modifier)
    - Lightning (1.05x modifier)
    - Poison (0.95x modifier)
    - Dark (1.15x modifier)
    - Holy (1.2x modifier)
  - FDamageInfo structure with detailed damage properties
  - Type-based damage modifiers
  - Armor reduction calculations (5% per armor rating)
  - Critical hit mechanics with CheckCritical()
  - Evasion system with CheckEvasion()
  - Block system with CheckBlock()
  - Damage causer tracking
  - OnDamageTaken events with type information

- **Skill Tree System**
  - Skill unlocking with dependency chains
  - FSkillNode with complete skill information
  - Skill points allocation system
  - Max level caps per skill
  - Requirement tracking (level, other skills)
  - Stat boost per skill level
  - OnSkillUnlocked and OnSkillPointsChanged events
  - AvailableSkillPoints tracking
  - Skill unlock validation

- **Faction & Reputation System**
  - Multiple faction support with FFactionData
  - Dynamic reputation changes with AddReputation()
  - 5 relationship tiers:
    - Hostile (0-20%)
    - Unfriendly (20-40%)
    - Neutral (40-60%)
    - Friendly (60-80%)
    - Allied (80-100%)
  - Reputation-based dialogue options
  - Max reputation caps per faction
  - OnReputationChanged and OnRelationshipChanged events
  - Faction discovery system with IsFactionKnown()
  - Faction registration for dynamic factions

- **Advanced Enemy AI**
  - AAdvancedEnemy class with multiple AI states:
    - Idle (passive waiting)
    - Patrol (predetermined path movement)
    - Alert (investigation state)
    - Chase (active pursuit)
    - Engage (combat engagement)
    - Flee (escape behavior)
    - Dead (post-death state)
  - Ability system integration for combat abilities
  - Dynamic health-based behavior changes
  - Flee threshold customization (default 25% health)
  - Aggression level tracking (0.0-1.0)
  - Advanced detection radius system
  - Alert radius for group reactions
  - Loot drop system with configurable loot tables
  - Drop chance system per enemy type
  - Health percentage tracking
  - SetAIState() for dynamic state changes

- **Save/Load System**
  - USaveGameSystem component
  - FGameSaveData structure with complete game state
  - Multi-slot save support
  - Playtime tracking in seconds
  - Player location persistence
  - Full character data storage
  - Inventory data serialization
  - Quest data preservation
  - Reputation/faction data persistence
  - Character stats snapshot
  - Save deletion with DeleteSave()
  - Save existence checking with DoesSaveExist()
  - OnGameSaved and OnGameLoaded events
  - Save slot enumeration with GetAllSaves()

### Changed
- Improved memory efficiency in container operations
- Enhanced delegate usage for decoupled system communication
- Optimized tick intervals for performance
- Better organization of header files

### Fixed
- Initial health value now properly synchronized in all systems
- Status effect cleanup on component destruction
- Inventory weight calculations for stack sizes

### Security
- No security-related changes in this version

### Performance
- Status effect updates batched at 0.1s intervals for 10x performance improvement
- Damage calculations optimized for real-time combat
- Inventory operations use efficient TArray operations

### Documentation
- Added comprehensive inline code comments
- Created usage examples for each system
- Added API reference documentation
- Included best practices guide

## [1.0.0] - 2024-01-01

### Added
- Initial project release
- Basic character system with movement
- Actor foundation classes
- Input handling framework
- Basic health system
- Simple inventory system
- Enemy character with patrol mechanics
- Weapon system with firing mechanics
- Game mode with score tracking
- HUD rendering system

### Known Limitations
- No multiplayer support
- Enemy pathfinding is basic (no NavMesh)
- Dialogue doesn't include animations
- Save system is structural only
- No UI framework integrated

---

## Version Format

- `MAJOR.MINOR.PATCH` (e.g., 2.0.0)
- MAJOR: Breaking changes
- MINOR: New features (backwards compatible)
- PATCH: Bug fixes (backwards compatible)

## Release Schedule

- **2.1.0** (Planned Q2 2024)
  - Behavior tree system
  - Advanced AI pathfinding
  - Animation integration

- **2.2.0** (Planned Q3 2024)
  - Multiplayer networking
  - Particle effects framework
  - Audio management system

- **3.0.0** (Planned Q4 2024)
  - Major UI framework
  - Advanced graphics features
  - Performance optimization tools

## How to Upgrade

### From 1.0.0 to 2.0.0

1. Backup your project
2. Update the code files
3. Recompile the project
4. Update any custom implementations to use new systems
5. Run all tests to ensure compatibility

**Breaking Changes:** None - fully backwards compatible

### Future Upgrades

Each release will include migration guides for breaking changes.

---

**Last Updated:** 2024-01-15
**Maintainers:** Unreal Engine Learning Community
