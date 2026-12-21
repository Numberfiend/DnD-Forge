#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "CharacterData.h"
#include "Components/Button.h"
#include "ForgeCharacterEditorWidget.generated.h"

UCLASS()
class DNDFORGE_API UForgeCharacterEditorWidget : public UUserWidget
{
    GENERATED_BODY()

public:

    UPROPERTY(BlueprintReadOnly, Category = "Character")
    ForgeCharacterData CurrentCharacterData;

    void SetCharacterData(const ForgeCharacterData& InCharacterData);

    const ForgeCharacterData& GetCharacterData() const;

    UFUNCTION()
    void ShowOriginTab();

    UFUNCTION()
    void ShowAbilityScoresTab();

    UFUNCTION()
    void ShowCombatTab();

    UFUNCTION()
    void ShowFeaturesTab();

    UFUNCTION()
    void ShowSpellTab();

    UFUNCTION()
    void ShowInventoryTab();

    UFUNCTION()
    void UpdateCharacterName(const FText& NewText);

    UFUNCTION()
    void UpdateSpecies(FString SelectedItem, ESelectInfo::Type SelectionType);

    UFUNCTION()
    void UpdateClass(FString SelectedItem, ESelectInfo::Type SelectionType);

    UFUNCTION()
    void UpdateBackground(const FText& NewText);

    UFUNCTION()
    void UpdateSubclass(const FText& NewText);


 

    UFUNCTION()
    void UpdateStrength(const FText& NewText);

    UFUNCTION()
    void UpdateDexterity(const FText& NewText);

    UFUNCTION()
    void UpdateConstitution(const FText& NewText);

    UFUNCTION()
    void UpdateIntelligence(const FText& NewText);

    UFUNCTION()
    void UpdateWisdom(const FText& NewText);

    UFUNCTION()
    void UpdateCharisma(const FText& NewText);

    void UpdateAbilityScore(const FText& NewText, const FString& AbilityName);

    UFUNCTION()
    void UpdateStrengthSavingThrow(bool bIsChecked);

    UFUNCTION()
    void UpdateDexteritySavingThrow(bool bIsChecked);

    UFUNCTION()
    void UpdateConstitutionSavingThrow(bool bIsChecked);

    UFUNCTION()
    void UpdateIntelligenceSavingThrow(bool bIsChecked);

    UFUNCTION()
    void UpdateWisdomSavingThrow(bool bIsChecked);

    UFUNCTION()
    void UpdateCharismaSavingThrow(bool bIsChecked);

    UFUNCTION()
    void UpdateSimpleMeleeWeapons(bool bIsChecked);

    UFUNCTION()
    void UpdateMartialMeleeWeapons(bool bIsChecked);

    UFUNCTION()
    void UpdateSimpleRangedWeapons(bool bIsChecked);

    UFUNCTION()
    void UpdateMartialRangedWeapons(bool bIsChecked);

    UFUNCTION()
    void UpdateLightArmour(bool bIsChecked);

    UFUNCTION()
    void UpdateMediumArmour(bool bIsChecked);

    UFUNCTION()
    void UpdateHeavyArmour(bool bIsChecked);

    UFUNCTION()
    void UpdateShields(bool bIsChecked);

    UFUNCTION()
    void UpdateLevel(const FText& NewText);

    UFUNCTION()
    void UpdateArmourClass(const FText& NewText);

    UFUNCTION()
    void UpdateMaximumHitPoints(const FText& NewText);

    UFUNCTION()
    void UpdateHitDie(const FText& NewText);

    UFUNCTION()
    void UpdateInitiative(const FText& NewText);

    UFUNCTION()
    void UpdateSpeed(const FText& NewText);

    UFUNCTION()
    void UpdateSize(const FText& NewText);

    UFUNCTION()
    void UpdatePassivePerception(const FText& NewText);

    UFUNCTION()
    void UpdateSpellcastingAbility(const FText& NewText);

    UFUNCTION()
    void UpdateSpellSaveDC(const FText& NewText);

    UFUNCTION()
    void UpdateSpellAttackBonus(const FText& NewText);

    void RefreshSavingThrowCheckboxes();
    void RefreshIdentity();
    void RefreshAbilityScores();
    void RefreshCombatFields();
    void RefreshWeaponAndArmourProficiencies();
    void RefreshClassFeatures();
    void RefreshSpeciesFeatures();
    void RefreshFeats();
    void RefreshSpells();
    void RefreshCurrency();
    void RefreshInventory();
    
    UFUNCTION()
    void AddInventoryItem();
    
    UFUNCTION()
    void AddClassFeature();

    UFUNCTION()
    void AddSpeciesFeature();

    UFUNCTION()
    void AddFeat();

    UFUNCTION()
    void AddSpell();


    UFUNCTION()
    void UpdateCurrencyFromUI();

private:

    void SetActiveTab(FName ActiveTab);
    
    UFUNCTION()
    void HandleOriginTab();

    UFUNCTION()
    void HandleAbilityScoresTab();

    UFUNCTION()
    void HandleCombatTab();

    UFUNCTION()
    void HandleFeaturesTab();

    UFUNCTION()
    void HandleSpellTab();

    UFUNCTION()
    void HandleInventoryTab();

protected:
    virtual void NativeConstruct() override;
};
