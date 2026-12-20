#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LevelSequence.h"
#include "CharacterData.h"
#include "Components/EditableTextBox.h"
#include "Components/TextBlock.h"
#include "Components/CheckBox.h"
#include "Components/ScrollBox.h"
#include "Camera/CameraActor.h"
#include "ForgePlayerController.generated.h"

class UUserWidget;
class UForgeCharacterEntryWidget;

UCLASS()
class DNDFORGE_API AForgePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
    ForgeCharacterData CurrentCharacterData;
    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> TitleScreenClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> MainHubClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> CharacterWorkshopClass;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> CreateCharacterClass;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> LoadCharacterClass;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> CharacterListEntryClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cinematics")
    TObjectPtr<ULevelSequence> HubToWorkshopSequence;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cinematics")
    TObjectPtr<ULevelSequence> WorkshopToHubSequence;
 
    UFUNCTION()
    void OnCharacterEntrySelected(const FString& CharacterName);

    UPROPERTY()
    TObjectPtr<UForgeCharacterEntryWidget> SelectedCharacterEntry = nullptr;

protected:

    virtual void BeginPlay() override;

    virtual bool InputKey(
        const FInputKeyEventArgs& Params
    ) override;

private:
    ACameraActor* FindMenuCamera(FName CameraName);

    FString SelectedCharacterName;

    UPROPERTY()
    TObjectPtr<UUserWidget> CurrentWidget;

    bool bShowingTitleScreen = false;

    void ShowMainHub();

    void SetMenuCamera(FName CameraName);

    UFUNCTION()
    void ShowCharacterWorkshop();
    UFUNCTION()
    void ShowCreateCharacter();

    UFUNCTION()
    void ShowLoadCharacter();

    UFUNCTION()
    void ReturnToWorkshop(); 
    UFUNCTION()
    void LoadSelectedCharacter();
    UFUNCTION()
    void ExitGame();

    void PlayHubToWorkshopSequence();
    UFUNCTION()
    void OnHubToWorkshopSequenceFinished();

    void PlayWorkshopToHubSequence();

    UFUNCTION()
    void ReturnToMainHub();

    UFUNCTION()
    void OnWorkshopToHubSequenceFinished();

    void SetCurrentWidget(TSubclassOf<UUserWidget> WidgetClass);

    UFUNCTION()
    void OnCharacterNameChanged(const FText& NewText);
    UFUNCTION()
    void OnSpeciesChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
    UFUNCTION()
    void OnClassChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
    UFUNCTION()
    void OnBackgroundChanged(const FText& NewText);
    UFUNCTION()
    void OnSubclassChanged(const FText& NewText);
    UFUNCTION()
    void SaveCharacter();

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

    void UpdateAbilityScore(const FText& NewText, const FString& AbilityName);

    //Ability Scores
    UPROPERTY()
    UEditableTextBox*StrengthTextBox;

    UPROPERTY()
    UTextBlock* StrengthModifierText;
    UPROPERTY()
    UEditableTextBox* DexterityTextBox;

    UPROPERTY()
    UTextBlock* DexterityModifierText;
    UPROPERTY()
    UEditableTextBox* ConstitutionTextBox;

    UPROPERTY()
    UTextBlock* ConstitutionModifierText;
    UPROPERTY()
    UEditableTextBox* IntelligenceTextBox;

    UPROPERTY()
    UTextBlock* IntelligenceModifierText;
    UPROPERTY()
    UEditableTextBox* WisdomTextBox;

    UPROPERTY()
    UTextBlock* WisdomModifierText;
    UPROPERTY()
    UEditableTextBox* CharismaTextBox;

    UPROPERTY()
    UTextBlock* CharismaModifierText;

    UPROPERTY()
    UCheckBox* StrengthSavingThrowCheckBox;
    UPROPERTY()
    UCheckBox* DexteritySavingThrowCheckBox;
    UPROPERTY()
    UCheckBox* ConstitutionSavingThrowCheckBox;
    UPROPERTY()
    UCheckBox* IntelligenceSavingThrowCheckBox;
    UPROPERTY()
    UCheckBox* WisdomSavingThrowCheckBox;
    UPROPERTY()
    UCheckBox* CharismaSavingThrowCheckBox;

    UPROPERTY()
    UEditableTextBox* Level;
    UPROPERTY()
    UEditableTextBox* ArmourClass;
    UPROPERTY()
    UEditableTextBox* HitPoint;
    UPROPERTY()
    UEditableTextBox* HitDie;
    UPROPERTY()
    UEditableTextBox* Initiative;
    UPROPERTY()
    UEditableTextBox* Speed;
    UPROPERTY()
    UEditableTextBox* Size;
    UPROPERTY()
    UEditableTextBox* PassivePerception;
    UPROPERTY()
    UEditableTextBox* SpellcastingAbility;
    UPROPERTY()
    UEditableTextBox* SpellSaveDC;
    UPROPERTY()
    UEditableTextBox* SpellAttackBonus;

    //Weapon Prof Checkboxes
    UPROPERTY()
    UCheckBox* SMW;
    UPROPERTY()
    UCheckBox* SRW;
    UPROPERTY()
    UCheckBox* MMW;
    UPROPERTY()
    UCheckBox* MRW;
    //Armour Prof Checkboxes
    UPROPERTY()
    UCheckBox* LightArmour;
    UPROPERTY()
    UCheckBox* MediumArmour;
    UPROPERTY()
    UCheckBox* HeavyArmour;
    UPROPERTY()
    UCheckBox* Shields;

    //Class/Species/Feats Inputs
    UPROPERTY()
    UEditableTextBox* ClassFeatureName;
    UPROPERTY()
    UEditableTextBox* ClassFeatureSource;
    UPROPERTY()
    UEditableTextBox* ClassFeaturePage;
    UPROPERTY()
    UEditableTextBox* SpeciesFeatureName;
    UPROPERTY()
    UEditableTextBox* SpeciesFeatureSource;
    UPROPERTY()
    UEditableTextBox* SpeciesFeaturePage;
    UPROPERTY()
    UEditableTextBox* FeatName;
    UPROPERTY()
    UEditableTextBox* FeatSource;
    UPROPERTY()
    UEditableTextBox* FeatPage;

    //Feature Scroll Boxes
    UPROPERTY()
    UScrollBox* ClassFeaturesScrollBox;
    UPROPERTY()
    UScrollBox* SpeciesFeaturesScrollBox;
    UPROPERTY()
    UScrollBox* FeatsScrollBox;

    //Add feature functions
    UFUNCTION()
    void AddClassFeature();
    UFUNCTION()
    void AddSpeciesFeature();
    UFUNCTION()
    void AddFeat();

    //Scroll box functions
    
    void RefreshClassFeatures();
   
    void RefreshSpeciesFeatures();
   
    void RefreshFeats();

    //SpellInputs
    UPROPERTY()
    UEditableTextBox* SpellName;
    UPROPERTY()
    UEditableTextBox* SpellType;
    UPROPERTY()
    UEditableTextBox* SpellLevel;

    //Spell scroll box
    UPROPERTY()
    UScrollBox* SpellsScrollBox;

    //Spell functions
    UFUNCTION()
    void AddSpell();
    void RefreshSpells();

    //Currency input fields
    UPROPERTY()
    UEditableTextBox* CopperPieces;
    UPROPERTY()
    UEditableTextBox* SilverPieces;
    UPROPERTY()
    UEditableTextBox* ElectrumPieces;
    UPROPERTY()
    UEditableTextBox* GoldPieces;
    UPROPERTY()
    UEditableTextBox* PlatinumPieces;

    void RefreshCurrency();

    UPROPERTY()
    UEditableTextBox* ItemName;
    UPROPERTY()
    UEditableTextBox* ItemQuantity;
    UPROPERTY()
    UEditableTextBox* ItemWeight;
    UPROPERTY()
    UScrollBox* InventoryScrollBox;

    UFUNCTION()
    void AddInventoryItem();
    void RefreshInventory();


    UFUNCTION()
    void OnStrengthChanged(const FText& NewText);

    UFUNCTION()
    void OnDexterityChanged(const FText& NewText);

    UFUNCTION()
    void OnConstitutionChanged(const FText& NewText);

    UFUNCTION()
    void OnIntelligenceChanged(const FText& NewText);

    UFUNCTION()
    void OnWisdomChanged(const FText& NewText);

    UFUNCTION()
    void OnCharismaChanged(const FText& NewText);

};