#pragma once

#include "CoreMinimal.h"
#include "CharacterData.generated.h"

USTRUCT(BlueprintType)
struct DNDFORGE_API ForgeCharacterFeature
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Feature")
    FString Name;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Feature")
    FString Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Feature")
    FString Source;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Feature")
    int32 Page = 0;
};

USTRUCT(BlueprintType)
struct DNDFORGE_API ForgeCharacterSpell
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spell")
    FString Name;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spell")
    FString Type;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spell")
    FString Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spell")
    int32 SpellLevel = 0;
};

USTRUCT(BlueprintType)
struct DNDFORGE_API ForgeInventoryItem
{
    GENERATED_BODY()

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    FString ItemName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    FString Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 Quantity = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    float Weight = 0.0f;

};

USTRUCT(BlueprintType)
struct ForgeCharacterData
{
    GENERATED_BODY()

public:

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Origin")
    FString CharacterName;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Origin")
    FString Description;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Origin")
    FString Species;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Origin")
    FString Class;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Origin")
    FString Subclass;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Origin")
    FString Background;


    //Ability Scores
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
    int32 Strength = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
    int32 Dexterity = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
    int32 Constitution = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
    int32 Intelligence = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
    int32 Wisdom = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Abilities")
    int32 Charisma = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Features")
    TArray<ForgeCharacterFeature> SpeciesFeatures;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Features")
    TArray<ForgeCharacterFeature> ClassFeatures;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Features")
    TArray<ForgeCharacterFeature> Feats;

    // Spells
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spells")
    TArray<ForgeCharacterSpell> Spells;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spells")
    FString SpellcastingAbility;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spells")
    int32 SpellSaveDC = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Spells")
    int32 SpellAttackBonus = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    TArray<ForgeInventoryItem> Inventory;

    // Currency
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 CopperPieces = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 SilverPieces = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 ElectrumPieces = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 GoldPieces = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Inventory")
    int32 PlatinumPieces = 0;

    //File Format
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Save")
    int32 FormatVersion = 1;

    //Combat
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 Level = 1;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 ArmourClass = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 MaximumHitPoints = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    FString HitDie;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 Initiative = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 Speed = 30;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    FString Size;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 PassivePerception = 30;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 CurrentHitPoints = 10;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 TempHitPoints = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 DeathSaveSuccess = 0;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Combat")
    int32 DeathSaveFail = 0;

    //Proficencies
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Proficiencies")
    TArray<FString> SavingThrowProficiencies;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Proficiencies")
    TArray<FString> SkillProficiencies;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Proficiencies")
    TArray<FString> WeaponProficiencies;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Proficiencies")
    TArray<FString> ArmourProficiencies;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Proficiencies")
    TArray<FString> ToolProficiencies;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Proficiencies")
    TArray<FString> Languages;

};
