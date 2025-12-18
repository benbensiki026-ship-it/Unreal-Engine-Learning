# Contributing to Unreal Engine Advanced Learning Project

First off, thank you for considering contributing to this project! It's people like you that make this learning resource so great. 🎉

## Code of Conduct

This project and everyone participating in it is governed by our Code of Conduct. By participating, you are expected to uphold this code. Please report unacceptable behavior to the project maintainers.

## How Can I Contribute?

### Reporting Bugs 🐛

Before creating a bug report, please check the issue list as you might find out that you don't need to create one. When you are creating a bug report, please include as many details as possible:

**How to Submit a Good Bug Report:**
- Use a clear and descriptive title
- Describe the exact steps to reproduce the problem
- Provide specific examples to demonstrate the steps
- Describe the behavior you observed after following the steps
- Explain which behavior you expected to see instead
- Include screenshots if possible
- Include your Unreal Engine version and platform (Windows/Linux/Mac)
- Include C++ compiler version if relevant

**Example Bug Report Template:**
```
Title: [System Name] - Brief description of bug

Description:
- UE version: 5.0
- Platform: Windows 10
- Compiler: Visual Studio 2022

Steps to reproduce:
1. ...
2. ...
3. ...

Expected behavior:
...

Actual behavior:
...

Additional context:
...
```

### Suggesting Enhancements 💡

Enhancement suggestions are tracked as GitHub issues. When creating an enhancement suggestion, please include:

- A clear and descriptive title
- A step-by-step description of the suggested enhancement
- Specific examples to demonstrate the steps
- Description of current behavior and new behavior
- Possible implementation approach (optional)

**Example Enhancement Template:**
```
Title: [System Name] - Feature request

Current behavior:
...

Desired behavior:
...

Why would this be useful:
...

Implementation suggestions:
...
```

### Pull Requests 🔄

**Before you start:**
1. Fork the repository and create your branch from `main`
2. If you've added code, add tests
3. Update documentation if needed
4. Follow the code style guidelines
5. Write clear commit messages

**Process:**
1. Create a feature branch (`git checkout -b feature/AmazingFeature`)
2. Commit your changes (`git commit -m 'Add some AmazingFeature'`)
3. Push to the branch (`git push origin feature/AmazingFeature`)
4. Open a Pull Request with a clear description

**Pull Request Requirements:**
- Describe the changes and why they're needed
- Link any related issues
- Include before/after screenshots if applicable
- Ensure all tests pass
- Update documentation as needed
- Follow code style guidelines

**Pull Request Template:**
```
## Description
Brief description of the changes

## Type of Change
- [ ] Bug fix
- [ ] New feature
- [ ] Breaking change
- [ ] Documentation update

## Related Issues
Fixes #(issue number)

## Testing
Describe testing you've done

## Checklist
- [ ] Code follows style guidelines
- [ ] Self-review completed
- [ ] Documentation updated
- [ ] Tests pass locally
- [ ] No new warnings generated
```

## Code Style Guidelines 📝

### C++ Code Style

We follow Unreal Engine's coding standards with the following conventions:

**Naming Conventions:**
```cpp
// Classes and Structs - PascalCase with prefix
class AMyCharacter : public ACharacter { };
struct FMyData { };

// Functions and Variables - camelCase
void MyFunction() { }
int32 myVariable = 0;

// Member variables - prefix with f, m, or b for booleans
float fMyFloat;
int32 iMyInt;
bool bIsActive;

// Constants - prefix with g for globals, k for class constants
static float gGlobalValue;
static const float kMaxHealth = 100.0f;

// Enums - prefix with E
enum class EMyState : uint8 {
    State1,
    State2,
    State3
};
```

**Formatting:**
- Use tabs (width = 4 spaces)
- Maximum line length: 120 characters
- Opening braces on same line
- Proper spacing around operators
- One declaration per line

**Example:**
```cpp
UCLASS()
class UNREALLEARNING_API AMyCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    AMyCharacter();

    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

    UFUNCTION(BlueprintCallable, Category = "Combat")
    void TakeDamage(float DamageAmount);

protected:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    float MaxHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
    float CurrentHealth;

private:
    void UpdateHealth();
    void NotifyHealthChanged();
};
```

### Comment Guidelines

**Use comments to explain WHY, not WHAT:**
```cpp
// Bad
int32 x = 5; // Set x to 5

// Good
// Damage is split into 5 damage instances for better visual feedback
int32 DamageInstanceCount = 5;
```

**Documentation Comments for Public APIs:**
```cpp
/**
 * Calculate the final damage after applying resistances and armor.
 * 
 * @param BaseDamage The initial damage amount
 * @param TargetArmor The target's armor rating
 * @param DamageType The type of damage being dealt
 * @return The final calculated damage
 */
float CalculateFinalDamage(float BaseDamage, float TargetArmor, EDamageType DamageType);
```

## Unreal Engine Specific Guidelines

### Property Declaration
```cpp
// Always use proper UPROPERTY specifiers
UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
float MaxHealth = 100.0f;

// For derived data
UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Combat")
float CurrentHealth;

// For internal use
UPROPERTY()
class UStatusEffectComponent* StatusEffectComponent;
```

### Function Declaration
```cpp
// Always specify categories and call types
UFUNCTION(BlueprintCallable, BlueprintPure, Category = "Combat")
float GetHealthPercent() const;

UFUNCTION(BlueprintImplementableEvent, Category = "Combat")
void OnHealthChanged(float NewHealth);
```

### Blueprint Integration
- Expose essential game logic to Blueprint
- Use `BlueprintReadOnly` for derived/calculated values
- Use `BlueprintCallable` for important functions
- Add meaningful categories for organization
- Document all Blueprint-exposed members

## Testing Requirements 🧪

### Before Submitting a PR:

1. **Compile without errors or warnings**
   ```bash
   # Visual Studio
   Build → Build Solution (Ctrl+Shift+B)
   
   # Or in editor
   Tools → Compile
   ```

2. **Test in-editor**
   - Start play in editor
   - Verify your changes work as intended
   - Check for crashes or warnings

3. **Check for performance issues**
   - Use Stat commands (Ctrl+Shift+`)
   - Look for spikes in frame time
   - Profile memory usage if adding large systems

### Test Checklist:
- [ ] Code compiles without errors
- [ ] Code compiles without warnings
- [ ] Feature works in-editor
- [ ] Feature works in packaged game
- [ ] No performance regression
- [ ] Existing tests still pass
- [ ] New tests added for new code

## Documentation Updates 📚

When adding or modifying features:

1. **Update README.md**
   - Add feature description
   - Add usage example
   - Add to feature list

2. **Add inline comments**
   - Comment complex algorithms
   - Explain non-obvious design decisions
   - Document assumptions

3. **Create code examples**
   - Show basic usage
   - Show advanced usage
   - Include error handling

4. **Update CHANGELOG.md**
   - Describe changes
   - Note breaking changes
   - Credit contributors

## Commit Message Guidelines

Use clear, descriptive commit messages:

```
[System Name] Brief description (max 50 chars)

More detailed explanation if needed. This should explain
the WHAT and WHY, not the HOW.

- Bullet point for major changes
- Another bullet point

Fixes #123
Related to #456
```

**Commit Types:**
- `feat:` New feature
- `fix:` Bug fix
- `docs:` Documentation changes
- `style:` Code style changes
- `refactor:` Code refactoring
- `perf:` Performance improvements
- `test:` Test additions/changes

## Process for Getting Changes Merged

1. Fork the repository
2. Create a feature branch
3. Make your changes
4. Write/update tests
5. Update documentation
6. Submit a Pull Request
7. Respond to review feedback
8. Once approved, your code gets merged!

## Recognition 🌟

Contributors will be recognized in:
- README.md contributors section
- GitHub contributors page
- Release notes (for significant contributions)

## Questions?

Feel free to open an issue with the `question` label or discuss in GitHub Discussions.

## Project Structure for Contributions

When adding new systems:

```
Source/UnrealLearning/
├── Public/
│   ├── Systems/
│   │   └── YourNewSystem.h         # Interface & declarations
│   └── Structures/
│       └── YourStructures.h        # Data structures
└── Private/
    └── Systems/
        └── YourNewSystem.cpp       # Implementation
```

## Additional Notes

- This is a learning project, so code quality and educational value are important
- Complex systems should have comprehensive documentation
- Examples and usage patterns are as important as the code itself
- Follow "teach by example" principle in all contributions

---

Thank you for contributing to make this project better! 🚀
