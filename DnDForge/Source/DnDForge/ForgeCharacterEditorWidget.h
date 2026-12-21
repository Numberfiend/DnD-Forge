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

    void RefreshClassFeatures();
    void RefreshSpeciesFeatures();
    void RefreshFeats();
    void RefreshSpells();
    void RefreshInventory();
    void RefreshCurrency();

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
