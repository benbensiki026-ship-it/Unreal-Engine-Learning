# Project Setup Guide

Complete step-by-step guide to set up the Unreal Engine Advanced Learning Project locally.

## 📋 Prerequisites

### System Requirements
- **OS**: Windows 10/11, macOS 10.15+, or Linux (Ubuntu 18.04+)
- **RAM**: Minimum 16GB (32GB recommended)
- **Disk Space**: 100GB+ for Unreal Engine + project
- **GPU**: NVIDIA/AMD/Intel with modern drivers

### Software Requirements
- **Unreal Engine**: 5.0 or later (5.3+ recommended)
- **Visual Studio 2019/2022** (Windows) or **Xcode 12+** (macOS)
- **Git**: Latest version
- **C++17 Compiler Support**

### Verify Your Environment

#### Windows
```bash
# Check Visual Studio installation
where cl.exe

# Check UE5 installation
ls "C:\Program Files\Epic Games\UE_5.3"
```

#### macOS
```bash
# Check Xcode installation
xcode-select -p

# Check UE5 installation
ls "/Applications/Unreal Engine/Engine/Binaries/Mac"
```

#### Linux
```bash
# Install required dependencies
sudo apt-get update
sudo apt-get install build-essential cmake

# Verify compiler
g++ --version
```

## 🚀 Installation Steps

### Step 1: Clone the Repository

```bash
# Using HTTPS
git clone https://github.com/yourusername/UnrealEngineLearning.git
cd UnrealEngineLearning

# Or using SSH (if you have SSH keys configured)
git clone git@github.com:yourusername/UnrealEngineLearning.git
cd UnrealEngineLearning
```

### Step 2: Initialize Submodules (if any)

```bash
git submodule update --init --recursive
```

### Step 3: Generate Project Files

#### Windows
```bash
# Using batch file
.\GenerateProjectFiles.bat

# Or using Unreal Automation Tool
"C:\Program Files\Epic Games\UE_5.3\Engine\Build\BatchFiles\Build.bat" UnrealLearning Win64 Development
```

#### macOS
```bash
# Using shell script
./GenerateProjectFiles.sh

# Or using Unreal Automation Tool
/Applications/Unreal\ Engine/Engine/Build/BatchFiles/Mac/Build.sh UnrealLearning Mac Development
```

#### Linux
```bash
# Using shell script
./GenerateProjectFiles.sh

# Or building directly
make -C Build
```

### Step 4: Open the Project

#### Method 1: Using Unreal Launcher
1. Open Epic Games Launcher
2. Go to "My Projects"
3. Click "Browse" and select the project folder
4. Click "Create Project" (select version 5.3+)

#### Method 2: Command Line
```bash
# Windows
"C:\Program Files\Epic Games\UE_5.3\Engine\Binaries\Win64\UnrealEditor.exe" UnrealLearning.uproject

# macOS
/Applications/Unreal\ Engine/Engine/Binaries/Mac/UE4Editor.app/Contents/MacOS/UE4Editor UnrealLearning.uproject

# Linux
/path/to/UE5.3/Engine/Binaries/Linux/UE4Editor UnrealLearning.uproject
```

#### Method 3: File Manager
1. Navigate to the project folder
2. Double-click `UnrealLearning.uproject`
3. Select your Unreal Engine version
4. Click "Generate Visual Studio project files"
5. Click "Open Project"

### Step 5: Compile the Project

Inside Unreal Editor:
1. Go to **Tools** → **Compile**
2. Wait for compilation to complete (may take 5-15 minutes first time)
3. Close and reopen the editor once complete

Or in Visual Studio:
1. Open `UnrealLearning.sln`
2. Set `UnrealLearning Editor` as startup project
3. Press F7 to compile
4. After compilation, launch from Visual Studio (F5)

### Step 6: Verify Installation

1. Open the project in Unreal Editor
2. Go to **Content Browser**
3. Check if `Source/` folder structure is visible
4. Create a new Blueprint to test compilation
5. Press Play to test the game

## 📁 Project Structure

```
UnrealLearning/
│
├── Source/
│   ├── UnrealLearning/
│   │   ├── Public/
│   │   │   ├── Systems/
│   │   │   │   ├── AbilitySystem.h
│   │   │   │   ├── LevelSystem.h
│   │   │   │   ├── StatusEffectComponent.h
│   │   │   │   ├── QuestSystem.h
│   │   │   │   ├── InventoryComponent.h
│   │   │   │   ├── DamageSystem.h
│   │   │   │   ├── SkillTreeSystem.h
│   │   │   │   ├── ReputationSystem.h
│   │   │   │   ├── SaveGameSystem.h
│   │   │   │   └── AdvancedEnemy.h
│   │   │   │
│   │   │   ├── Structures/
│   │   │   │   ├── ItemStructures.h
│   │   │   │   ├── QuestStructures.h
│   │   │   │   ├── StatStructures.h
│   │   │   │   └── EffectStructures.h
│   │   │   │
│   │   │   ├── Characters/
│   │   │   │   ├── PlayerCharacter.h
│   │   │   │   └── EnemyCharacter.h
│   │   │   │
│   │   │   └── Gameplay/
│   │   │       ├── GameMode.h
│   │   │       ├── PlayerController.h
│   │   │       └── HUD.h
│   │   │
│   │   └── Private/
│   │       ├── Systems/
│   │       │   └── [Implementation files]
│   │       ├── Characters/
│   │       │   └── [Implementation files]
│   │       └── Gameplay/
│   │           └── [Implementation files]
│   │
│   └── UnrealLearning.Build.cs
│
├── Content/
│   ├── Maps/
│   │   └── MainMap.umap
│   ├── Blueprints/
│   ├── Materials/
│   ├── Meshes/
│   ├── Animations/
│   └── Audio/
│
├── Binaries/
│   ├── Win64/
│   │   └── UnrealEditor-UnrealLearning.dll
│   ├── Mac/
│   └── Linux/
│
├── Intermediate/
│   └── [Generated files]
│
├── Saved/
│   ├── Logs/
│   └── Screenshots/
│
├── UnrealLearning.uproject
├── UnrealLearning.Build.cs
├── GenerateProjectFiles.bat
├── GenerateProjectFiles.sh
│
├── README.md
├── CHANGELOG.md
├── CONTRIBUTING.md
├── LICENSE
├── .gitignore
│
└── Docs/
    ├── SETUP.md (this file)
    ├── API_REFERENCE.md
    ├── SYSTEM_OVERVIEW.md
    ├── TROUBLESHOOTING.md
    └── EXAMPLES.md
```

## ⚙️ Configuration

### Update .Build.cs File

Edit `Source/UnrealLearning/UnrealLearning.Build.cs`:

```csharp
public class UnrealLearning : ModuleRules
{
    public UnrealLearning(ReadOnlyTargetRules Target) : base(Target)
    {
        PCHUsage = PCHUsageMode.UseExplicitOrSharedPCHs;

        PublicDependencyModuleNames.AddRange(new string[] {
            "Core",
            "CoreUObject",
            "Engine",
            "InputCore",
            "EnhancedInput",
            "GameplayTasks",
            "AIModule"
        });

        // Additional module includes if needed
        // PrivateIncludePaths.AddRange(new string[] { });
    }
}
```

### Configure Project Settings

1. **Edit** → **Project Settings**

#### Engine
- **Default Game Mode**: Set to your custom game mode
- **Default Pawn Class**: Set to your player character

#### Input
- **Enhanced Input System**: Enabled
- **Input Mappings**: Configure your key bindings

#### Physics
- **Engine**: PhysX (5.0) or Chaos (5.1+)

#### Rendering
- **RHI**: DirectX 12 (Windows) or Metal (macOS)

### IDE Configuration

#### Visual Studio
1. Tools → Options → Text Editor → C/C++ → Advanced
   - Set "Rescan Solution" to True
   - Set "IntelliSense Engine" to "Tag Parser"

2. Set Intellisense to include Unreal Engine paths

#### Xcode
1. Preferences → Locations → Source Trees
2. Add UE_SOURCE: Path to UE5 source code

## 🧪 Testing Your Installation

### Test 1: Basic Compilation
```cpp
// Create a simple test class
UCLASS()
class UNREALLEARNING_API ATestActor : public AActor
{
    GENERATED_BODY()
    
public:
    ATestActor();
};
```

Compile (Ctrl+Alt+F11 or Tools → Compile)

### Test 2: Create a Blueprint
1. Right-click in Content Browser
2. Create Blueprint based on Actor
3. Compile and Save
4. Close and reopen to verify persistence

### Test 3: Play in Editor
1. Click "Play" button
2. Check console for any errors
3. Verify character movement (if implemented)

### Test 4: Package the Game
1. File → Package Project → Windows (or your OS)
2. Select output folder
3. Wait for packaging to complete
4. Navigate to Binaries and run executable

## 🔧 Troubleshooting

### Common Issues

#### Issue: Cannot find Unreal Engine installation
**Solution:**
```bash
# Windows - Register engine
"C:\Program Files\Epic Games\UE_5.3\Engine\Build\BatchFiles\Register.bat"

# Or add to environment variables
UNREAL_ENGINE_ROOT=C:\Program Files\Epic Games\UE_5.3
```

#### Issue: Compilation errors with enhanced input
**Solution:**
1. Delete `Binaries/`, `Intermediate/`, `Saved/` folders
2. Right-click `.uproject` → Generate Visual Studio project files
3. Recompile in Visual Studio

#### Issue: Out of memory during compilation
**Solution:**
- Close other applications
- Use parallel compilation: `UnrealBuildTool -Parallel=4`
- Increase virtual memory (20GB+)

#### Issue: Cannot open project with newer/older UE version
**Solution:**
```bash
# Update to compatible version
# Edit UnrealLearning.uproject
{
    "FileVersion": 3,
    "EngineAssociation": "5.3",  # Change to your version
    "Category": "Learning",
    "Description": "Unreal Engine Advanced Learning Project"
}
```

#### Issue: Git LFS not installed
**Solution:**
```bash
# Install Git LFS
git lfs install

# Pull LFS files
git lfs pull
```

### Performance Issues

**If editor is slow:**
1. Edit → Editor Preferences → Engine → Rendering
   - Disable Real-time Rendering
   - Lower preview quality

2. Edit → Editor Preferences → Engine → General
   - Disable source code editor integration

3. File → Open Level Streaming Volumes
   - Implement level streaming for large maps

**If game is slow:**
1. Tools → Profile the game using Insights
2. Check for draw call overhead
3. Verify LOD distances are correct
4. Use stat commands to identify bottlenecks

## 📚 Next Steps

1. **Explore the Code**
   - Read through system implementations
   - Understand class hierarchies
   - Study the event system

2. **Create a Simple Game**
   - Use the framework to build a small game
   - Implement custom abilities
   - Create custom quests

3. **Extend the Systems**
   - Add new effect types
   - Create unique enemies
   - Implement level progression

4. **Contribute Back**
   - Submit bug reports
   - Propose enhancements
   - Share your improvements

## 📞 Getting Help

### Resources
- [Official Unreal Documentation](https://docs.unrealengine.com/)
- [GitHub Issues](https://github.com/yourrepo/issues)
- [Community Discord](https://discord.gg/unreal)
- [Unreal Forums](https://forums.unrealengine.com/)

### Support Channels
- **Bugs**: Report on GitHub Issues
- **Questions**: Use GitHub Discussions
- **Suggestions**: Open Enhancement issues

## ✅ Checklist

Before starting development:

- [ ] Unreal Engine 5.0+ installed and working
- [ ] Visual Studio/Xcode/Build tools installed
- [ ] Project cloned successfully
- [ ] Project files generated
- [ ] Project opens in editor
- [ ] Project compiles without errors
- [ ] Play test works
- [ ] Can create blueprints
- [ ] C++ can be edited and recompiled

## 📝 Additional Notes

- **First Compile**: May take 15-30 minutes
- **Subsequent Compiles**: 2-5 minutes (depending on changes)
- **Project Size**: ~500MB base + Engine installation
- **Development Builds**: 50GB+ recommended
- **Packaged Game**: 5-10GB

---

**Last Updated**: 2024-01-15
**Tested With**: UE 5.3.0, VS 2022, macOS 13.1, Ubuntu 22.04
