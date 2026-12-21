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


    void RefreshIdentity();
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
