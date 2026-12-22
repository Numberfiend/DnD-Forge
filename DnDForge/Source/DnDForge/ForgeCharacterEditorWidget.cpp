#include "ForgeCharacterEditorWidget.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/EditableTextBox.h"
#include "Components/ComboBoxString.h"
#include "Components/CheckBox.h"

void UForgeCharacterEditorWidget::SetCharacterData(
    const ForgeCharacterData& InCharacterData)
{
    CurrentCharacterData = InCharacterData;
}

const ForgeCharacterData&
UForgeCharacterEditorWidget::GetCharacterData() const
{
    return CurrentCharacterData;
}

void UForgeCharacterEditorWidget::ShowOriginTab()
{
    SetActiveTab(TEXT("Origin"));
}

void UForgeCharacterEditorWidget::ShowAbilityScoresTab()
{
    SetActiveTab(TEXT("AbilityScores"));
}

void UForgeCharacterEditorWidget::ShowCombatTab()
{
    SetActiveTab(TEXT("Combat"));
}

void UForgeCharacterEditorWidget::ShowFeaturesTab()
{
    SetActiveTab(TEXT("Features"));
}

void UForgeCharacterEditorWidget::ShowSpellTab()
{
    SetActiveTab(TEXT("Spells"));
}

void UForgeCharacterEditorWidget::ShowInventoryTab()
{
    SetActiveTab(TEXT("Inventory"));
}

void UForgeCharacterEditorWidget::SetActiveTab(FName ActiveTab)
{
    auto SetPanelVisibility = [this, ActiveTab](
        FName PanelName,
        FName TabName)
        {
            if (UWidget* Panel = GetWidgetFromName(PanelName))
            {
                Panel->SetVisibility(
                    ActiveTab == TabName
                    ? ESlateVisibility::Visible
                    : ESlateVisibility::Collapsed
                );
            }
        };

    
    SetPanelVisibility(TEXT("VB_Origin"), TEXT("Origin"));
      
    SetPanelVisibility(TEXT("VB_AbilityScores"), TEXT("AbilityScores"));

 
    SetPanelVisibility(TEXT("VB_Combat"), TEXT("Combat"));
    SetPanelVisibility(TEXT("VB_Combat_1"), TEXT("Combat"));
    SetPanelVisibility(TEXT("VB_Combat_2"), TEXT("Combat"));

    SetPanelVisibility(TEXT("VB_ClassFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("VB_SpeciesFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("VB_Feats"), TEXT("Features"));

    SetPanelVisibility(TEXT("SB_ClassFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("SB_SpeciesFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("SB_Feats"), TEXT("Features"));

  
    SetPanelVisibility(TEXT("VB_Spells"), TEXT("Spells"));
    SetPanelVisibility(TEXT("SB_SpellList"), TEXT("Spells"));

    
    SetPanelVisibility(TEXT("VB_Inventory"), TEXT("Inventory"));
    SetPanelVisibility(TEXT("SB_InventoryList"), TEXT("Inventory"));
    SetPanelVisibility(TEXT("VB_Currency"), TEXT("Inventory"));
}

void UForgeCharacterEditorWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (UButton* Button = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_Origin"))))
    {
        Button->OnClicked.AddUniqueDynamic(
            this, &UForgeCharacterEditorWidget::HandleOriginTab);
    }

    if (UButton* Button = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_Abilities"))))
    {
        Button->OnClicked.AddUniqueDynamic(
            this, &UForgeCharacterEditorWidget::HandleAbilityScoresTab);
    }

    if (UButton* Button = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_Combat"))))
    {
        Button->OnClicked.AddUniqueDynamic(
            this, &UForgeCharacterEditorWidget::HandleCombatTab);
    }

    if (UButton* Button = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_Features"))))
    {
        Button->OnClicked.AddUniqueDynamic(
            this, &UForgeCharacterEditorWidget::HandleFeaturesTab);
    }

    if (UButton* Button = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_Spells"))))
    {
        Button->OnClicked.AddUniqueDynamic(
            this, &UForgeCharacterEditorWidget::HandleSpellTab);
    }

    if (UButton* Button = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_Inventory"))))
    {
        Button->OnClicked.AddUniqueDynamic(
            this, &UForgeCharacterEditorWidget::HandleInventoryTab);
    }


    if (UEditableTextBox* NameTextBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_CharacterName"))))
    {
        NameTextBox->OnTextChanged.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::UpdateCharacterName
        );
    }

    if (UComboBoxString* SpeciesCombo =
        Cast<UComboBoxString>(GetWidgetFromName(TEXT("CMB_Species"))))
    {
        SpeciesCombo->OnSelectionChanged.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::UpdateSpecies
        );
    }

    if (UComboBoxString* ClassCombo =
        Cast<UComboBoxString>(GetWidgetFromName(TEXT("CMB_Class"))))
    {
        ClassCombo->OnSelectionChanged.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::UpdateClass
        );
    }

    if (UEditableTextBox* BackgroundTextBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Background"))))
    {
        BackgroundTextBox->OnTextChanged.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::UpdateBackground
        );
    }

    if (UEditableTextBox* SubclassTextBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Subclass"))))
    {
        SubclassTextBox->OnTextChanged.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::UpdateSubclass
        );
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Strength"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateStrength);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Dexterity"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateDexterity);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Constitution"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateConstitution);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Intelligence"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateIntelligence);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Wisdom"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateWisdom);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Charisma"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateCharisma);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_StrengthSavingThrow"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateStrengthSavingThrow);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_DexteritySavingThrow"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateDexteritySavingThrow);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_ConstitutionSavingThrow"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateConstitutionSavingThrow);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_IntelligenceSavingThrow"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateIntelligenceSavingThrow);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_WisdomSavingThrow"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateWisdomSavingThrow);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_CharismaSavingThrow"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateCharismaSavingThrow);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_SMW"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateSimpleMeleeWeapons);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_SRW"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateSimpleRangedWeapons);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_MMW"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateMartialMeleeWeapons);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_MRW"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateMartialRangedWeapons);
    }


    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_LA"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateLightArmour);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_MA"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateMediumArmour);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_HA"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateHeavyArmour);
    }

    if (UCheckBox* Box = Cast<UCheckBox>(GetWidgetFromName(TEXT("CB_Sh"))))
    {
        Box->OnCheckStateChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateShields);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Level"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateLevel);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_ArmourClass"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateArmourClass);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_HitPoints"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateMaximumHitPoints);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_HitDie"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateHitDie);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Initiative"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateInitiative);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Speed"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateSpeed);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Size"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateSize);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_PassivePerception"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdatePassivePerception);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_SpellcastingAbility"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateSpellcastingAbility);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_SpellSaveDC"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateSpellSaveDC);
    }

    if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_SpellAttackBonus"))))
    {
        Box->OnTextChanged.AddDynamic(this, &UForgeCharacterEditorWidget::UpdateSpellAttackBonus);
    }

    if (UButton* AddClassFeatureButton = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_AddClassFeature"))))
    {
        AddClassFeatureButton->OnClicked.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::AddClassFeature
        );
    }

    if (UButton* AddSpeciesFeatureButton = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_AddSpeciesFeature"))))
    {
        AddSpeciesFeatureButton->OnClicked.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::AddSpeciesFeature
        );
    }

    if (UButton* AddFeatButton = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_AddFeat"))))
    {
        AddFeatButton->OnClicked.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::AddFeat
        );
    }

    if (UButton* AddSpellButton = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_AddSpell"))))
    {
        AddSpellButton->OnClicked.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::AddSpell
        );
    }


    if (UButton* AddItemButton = Cast<UButton>(
        GetWidgetFromName(TEXT("BTN_AddItem"))))
    {
        AddItemButton->OnClicked.AddDynamic(
            this,
            &UForgeCharacterEditorWidget::AddInventoryItem
        );
    }
    ShowOriginTab();

}

void UForgeCharacterEditorWidget::HandleOriginTab()
{
    ShowOriginTab();
}

void UForgeCharacterEditorWidget::HandleAbilityScoresTab()
{
    ShowAbilityScoresTab();
}

void UForgeCharacterEditorWidget::HandleCombatTab()
{
    ShowCombatTab();
}

void UForgeCharacterEditorWidget::HandleFeaturesTab()
{
    ShowFeaturesTab();

    RefreshClassFeatures();
    RefreshSpeciesFeatures();
    RefreshFeats();
}

void UForgeCharacterEditorWidget::HandleSpellTab()
{
    ShowSpellTab();

    RefreshSpells();
}

void UForgeCharacterEditorWidget::HandleInventoryTab()
{
    ShowInventoryTab();

    RefreshInventory();
    RefreshCurrency();
}

void UForgeCharacterEditorWidget::UpdateCharacterName(const FText& NewText)
{
    CurrentCharacterData.CharacterName = NewText.ToString();
}

void UForgeCharacterEditorWidget::UpdateSpecies(
    FString SelectedItem,
    ESelectInfo::Type SelectionType)
{
    CurrentCharacterData.Species = SelectedItem;
}

void UForgeCharacterEditorWidget::UpdateClass(
    FString SelectedItem,
    ESelectInfo::Type SelectionType)
{
    CurrentCharacterData.Class = SelectedItem;
}

void UForgeCharacterEditorWidget::UpdateBackground(const FText& NewText)
{
    CurrentCharacterData.Background = NewText.ToString();
}

void UForgeCharacterEditorWidget::UpdateSubclass(const FText& NewText)
{
    CurrentCharacterData.Subclass = NewText.ToString();
}

void UForgeCharacterEditorWidget::UpdateStrength(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Strength"));
}

void UForgeCharacterEditorWidget::UpdateDexterity(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Dexterity"));
}

void UForgeCharacterEditorWidget::UpdateConstitution(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Constitution"));
}

void UForgeCharacterEditorWidget::UpdateIntelligence(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Intelligence"));
}

void UForgeCharacterEditorWidget::UpdateWisdom(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Wisdom"));
}

void UForgeCharacterEditorWidget::UpdateCharisma(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Charisma"));
}

void UForgeCharacterEditorWidget::UpdateAbilityScore(
    const FText& NewText,
    const FString& AbilityName)
{
    const int32 NewValue = FCString::Atoi(*NewText.ToString());

    int32* Score = nullptr;
    UTextBlock* ModifierText = nullptr;

    if (AbilityName == TEXT("Strength"))
    {
        Score = &CurrentCharacterData.Strength;
        ModifierText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TXT_StrengthModifier")));
    }
    else if (AbilityName == TEXT("Dexterity"))
    {
        Score = &CurrentCharacterData.Dexterity;
        ModifierText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TXT_DexterityModifier")));
    }
    else if (AbilityName == TEXT("Constitution"))
    {
        Score = &CurrentCharacterData.Constitution;
        ModifierText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TXT_ConstitutionModifier")));
    }
    else if (AbilityName == TEXT("Intelligence"))
    {
        Score = &CurrentCharacterData.Intelligence;
        ModifierText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TXT_IntelligenceModifier")));
    }
    else if (AbilityName == TEXT("Wisdom"))
    {
        Score = &CurrentCharacterData.Wisdom;
        ModifierText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TXT_WisdomModifier")));
    }
    else if (AbilityName == TEXT("Charisma"))
    {
        Score = &CurrentCharacterData.Charisma;
        ModifierText = Cast<UTextBlock>(GetWidgetFromName(TEXT("TXT_CharismaModifier")));
    }

    if (!Score || !ModifierText)
    {
        return;
    }

    *Score = NewValue;

    const int32 Modifier = FMath::FloorToInt((NewValue - 10) / 2.0f);

    const FString ModifierString = FString::Printf(
        TEXT("Modifier: %s%d"),
        Modifier >= 0 ? TEXT("+") : TEXT(""),
        Modifier
    );

    ModifierText->SetText(FText::FromString(ModifierString));
}

void UForgeCharacterEditorWidget::RefreshAbilityScores()
{
    const TArray<TPair<FString, FString>> AbilityWidgets =
    {
        { TEXT("Strength"), TEXT("TXT_Strength") },
        { TEXT("Dexterity"), TEXT("TXT_Dexterity") },
        { TEXT("Constitution"), TEXT("TXT_Constitution") },
        { TEXT("Intelligence"), TEXT("TXT_Intelligence") },
        { TEXT("Wisdom"), TEXT("TXT_Wisdom") },
        { TEXT("Charisma"), TEXT("TXT_Charisma") }
    };

    for (const TPair<FString, FString>& Ability : AbilityWidgets)
    {
        UEditableTextBox* ScoreBox =
            Cast<UEditableTextBox>(GetWidgetFromName(*Ability.Value));

        if (!ScoreBox)
        {
            continue;
        }

        int32 Score = 10;

        if (Ability.Key == TEXT("Strength")) Score = CurrentCharacterData.Strength;
        else if (Ability.Key == TEXT("Dexterity")) Score = CurrentCharacterData.Dexterity;
        else if (Ability.Key == TEXT("Constitution")) Score = CurrentCharacterData.Constitution;
        else if (Ability.Key == TEXT("Intelligence")) Score = CurrentCharacterData.Intelligence;
        else if (Ability.Key == TEXT("Wisdom")) Score = CurrentCharacterData.Wisdom;
        else if (Ability.Key == TEXT("Charisma")) Score = CurrentCharacterData.Charisma;

        ScoreBox->SetText(FText::AsNumber(Score));
        UpdateAbilityScore(ScoreBox->GetText(), Ability.Key);
    }
}

void UForgeCharacterEditorWidget::UpdateStrengthSavingThrow(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.SavingThrowProficiencies.AddUnique(TEXT("Str"));
    else
        CurrentCharacterData.SavingThrowProficiencies.Remove(TEXT("Str"));
}

void UForgeCharacterEditorWidget::UpdateDexteritySavingThrow(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.SavingThrowProficiencies.AddUnique(TEXT("Dex"));
    else
        CurrentCharacterData.SavingThrowProficiencies.Remove(TEXT("Dex"));
}

void UForgeCharacterEditorWidget::UpdateConstitutionSavingThrow(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.SavingThrowProficiencies.AddUnique(TEXT("Con"));
    else
        CurrentCharacterData.SavingThrowProficiencies.Remove(TEXT("Con"));
}

void UForgeCharacterEditorWidget::UpdateIntelligenceSavingThrow(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.SavingThrowProficiencies.AddUnique(TEXT("Int"));
    else
        CurrentCharacterData.SavingThrowProficiencies.Remove(TEXT("Int"));
}

void UForgeCharacterEditorWidget::UpdateWisdomSavingThrow(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.SavingThrowProficiencies.AddUnique(TEXT("Wis"));
    else
        CurrentCharacterData.SavingThrowProficiencies.Remove(TEXT("Wis"));
}

void UForgeCharacterEditorWidget::UpdateCharismaSavingThrow(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.SavingThrowProficiencies.AddUnique(TEXT("Cha"));
    else
        CurrentCharacterData.SavingThrowProficiencies.Remove(TEXT("Cha"));
}

void UForgeCharacterEditorWidget::UpdateSimpleMeleeWeapons(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.WeaponProficiencies.AddUnique(TEXT("Simple Melee Weapons"));
    else
        CurrentCharacterData.WeaponProficiencies.Remove(TEXT("Simple Melee Weapons"));
}

void UForgeCharacterEditorWidget::UpdateMartialMeleeWeapons(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.WeaponProficiencies.AddUnique(TEXT("Simple Martial Weapons"));
    else
        CurrentCharacterData.WeaponProficiencies.Remove(TEXT("Simple Martial Weapons"));
}

void UForgeCharacterEditorWidget::UpdateSimpleRangedWeapons(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.WeaponProficiencies.AddUnique(TEXT("Simple Ranged Weapons"));
    else
        CurrentCharacterData.WeaponProficiencies.Remove(TEXT("Simple Ranged Weapons"));
}

void UForgeCharacterEditorWidget::UpdateMartialRangedWeapons(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.WeaponProficiencies.AddUnique(TEXT("Martial Ranged Weapons"));
    else
        CurrentCharacterData.WeaponProficiencies.Remove(TEXT("Martial Ranged Weapons"));
}

void UForgeCharacterEditorWidget::UpdateLightArmour(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.ArmourProficiencies.AddUnique(TEXT("Light Armour"));
    else
        CurrentCharacterData.ArmourProficiencies.Remove(TEXT("Light Armour"));
}

void UForgeCharacterEditorWidget::UpdateMediumArmour(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.ArmourProficiencies.AddUnique(TEXT("Medium Armour"));
    else
        CurrentCharacterData.ArmourProficiencies.Remove(TEXT("Medium Armour"));
}

void UForgeCharacterEditorWidget::UpdateHeavyArmour(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.ArmourProficiencies.AddUnique(TEXT("Heavy Armour"));
    else
        CurrentCharacterData.ArmourProficiencies.Remove(TEXT("Heavy Armour"));
}

void UForgeCharacterEditorWidget::UpdateShields(bool bIsChecked)
{
    if (bIsChecked)
        CurrentCharacterData.ArmourProficiencies.AddUnique(TEXT("Shields"));
    else
        CurrentCharacterData.ArmourProficiencies.Remove(TEXT("Shields"));
}

void UForgeCharacterEditorWidget::UpdateLevel(const FText& NewText)
{
    CurrentCharacterData.Level = FCString::Atoi(*NewText.ToString());
}

void UForgeCharacterEditorWidget::UpdateArmourClass(const FText& NewText)
{
    CurrentCharacterData.ArmourClass = FCString::Atoi(*NewText.ToString());
}

void UForgeCharacterEditorWidget::UpdateMaximumHitPoints(const FText& NewText)
{
    CurrentCharacterData.MaximumHitPoints = FCString::Atoi(*NewText.ToString());
}

void UForgeCharacterEditorWidget::UpdateHitDie(const FText& NewText)
{
    CurrentCharacterData.HitDie = NewText.ToString();
}

void UForgeCharacterEditorWidget::UpdateInitiative(const FText& NewText)
{
    CurrentCharacterData.Initiative = FCString::Atoi(*NewText.ToString());
}

void UForgeCharacterEditorWidget::UpdateSpeed(const FText& NewText)
{
    CurrentCharacterData.Speed = FCString::Atoi(*NewText.ToString());
}

void UForgeCharacterEditorWidget::UpdateSize(const FText& NewText)
{
    CurrentCharacterData.Size = NewText.ToString();
}

void UForgeCharacterEditorWidget::UpdatePassivePerception(const FText& NewText)
{
    CurrentCharacterData.PassivePerception = FCString::Atoi(*NewText.ToString());
}

void UForgeCharacterEditorWidget::UpdateSpellcastingAbility(const FText& NewText)
{
    CurrentCharacterData.SpellcastingAbility = NewText.ToString();
}

void UForgeCharacterEditorWidget::UpdateSpellSaveDC(const FText& NewText)
{
    CurrentCharacterData.SpellSaveDC = FCString::Atoi(*NewText.ToString());
}

void UForgeCharacterEditorWidget::UpdateSpellAttackBonus(const FText& NewText)
{
    CurrentCharacterData.SpellAttackBonus = FCString::Atoi(*NewText.ToString());
}



void UForgeCharacterEditorWidget::RefreshIdentity()
{
    if (UEditableTextBox* NameTextBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_CharacterName"))))
    {
        NameTextBox->SetText(
            FText::FromString(CurrentCharacterData.CharacterName)
        );
    }

    if (UComboBoxString* SpeciesCombo =
        Cast<UComboBoxString>(GetWidgetFromName(TEXT("CMB_Species"))))
    {
        SpeciesCombo->SetSelectedOption(CurrentCharacterData.Species);
    }

    if (UComboBoxString* ClassCombo =
        Cast<UComboBoxString>(GetWidgetFromName(TEXT("CMB_Class"))))
    {
        ClassCombo->SetSelectedOption(CurrentCharacterData.Class);
    }

    if (UEditableTextBox* BackgroundTextBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Background"))))
    {
        BackgroundTextBox->SetText(
            FText::FromString(CurrentCharacterData.Background)
        );
    }

    if (UEditableTextBox* SubclassTextBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Subclass"))))
    {
        SubclassTextBox->SetText(
            FText::FromString(CurrentCharacterData.Subclass)
        );
    }
}

void UForgeCharacterEditorWidget::RefreshSavingThrowCheckboxes()
{
    const TArray<TPair<FString, FString>> SavingThrowWidgets =
    {
        { TEXT("Str"), TEXT("CB_StrengthSavingThrow") },
        { TEXT("Dex"), TEXT("CB_DexteritySavingThrow") },
        { TEXT("Con"), TEXT("CB_ConstitutionSavingThrow") },
        { TEXT("Int"), TEXT("CB_IntelligenceSavingThrow") },
        { TEXT("Wis"), TEXT("CB_WisdomSavingThrow") },
        { TEXT("Cha"), TEXT("CB_CharismaSavingThrow") }
    };

    for (const TPair<FString, FString>& Entry : SavingThrowWidgets)
    {
        if (UCheckBox* CheckBox = Cast<UCheckBox>(
            GetWidgetFromName(*Entry.Value)))
        {
            CheckBox->SetIsChecked(
                CurrentCharacterData.SavingThrowProficiencies.Contains(
                    Entry.Key
                )
            );
        }
    }
}

void UForgeCharacterEditorWidget::RefreshWeaponAndArmourProficiencies()
{
    const TArray<TPair<FString, FString>> WeaponWidgets =
    {
        { TEXT("Simple Melee Weapons"), TEXT("CB_SMW") },
        { TEXT("Simple Ranged Weapons"), TEXT("CB_SRW") },
        { TEXT("Martial Melee Weapons"), TEXT("CB_MMW") },
        { TEXT("Martial Ranged Weapons"), TEXT("CB_MRW") }
    };

    for (const TPair<FString, FString>& Entry : WeaponWidgets)
    {
        if (UCheckBox* CheckBox = Cast<UCheckBox>(GetWidgetFromName(*Entry.Value)))
        {
            CheckBox->SetIsChecked(
                CurrentCharacterData.WeaponProficiencies.Contains(Entry.Key)
            );
        }
    }

    const TArray<TPair<FString, FString>> ArmourWidgets =
    {
        { TEXT("Light Armour"), TEXT("CB_LA") },
        { TEXT("Medium Armour"), TEXT("CB_MA") },
        { TEXT("Heavy Armour"), TEXT("CB_HA") },
        { TEXT("Shields"), TEXT("CB_Sh") }
    };

    for (const TPair<FString, FString>& Entry : ArmourWidgets)
    {
        if (UCheckBox* CheckBox = Cast<UCheckBox>(GetWidgetFromName(*Entry.Value)))
        {
            CheckBox->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(Entry.Key)
            );
        }
    }
}

void UForgeCharacterEditorWidget::RefreshCombatFields()
{
    auto SetTextField = [this](const TCHAR* WidgetName, const FString& Value)
        {
            if (UEditableTextBox* Box = Cast<UEditableTextBox>(GetWidgetFromName(WidgetName)))
            {
                Box->SetText(FText::FromString(Value));
            }
        };

    SetTextField(TEXT("TXT_Level"), FString::FromInt(CurrentCharacterData.Level));
    SetTextField(TEXT("TXT_ArmourClass"), FString::FromInt(CurrentCharacterData.ArmourClass));
    SetTextField(TEXT("TXT_HitPoint"), FString::FromInt(CurrentCharacterData.MaximumHitPoints));
    SetTextField(TEXT("TXT_HitDie"), CurrentCharacterData.HitDie);
    SetTextField(TEXT("TXT_Initiative"), FString::FromInt(CurrentCharacterData.Initiative));
    SetTextField(TEXT("TXT_Speed"), FString::FromInt(CurrentCharacterData.Speed));
    SetTextField(TEXT("TXT_Size"), CurrentCharacterData.Size);
    SetTextField(TEXT("TXT_PassivePerception"), FString::FromInt(CurrentCharacterData.PassivePerception));
    SetTextField(TEXT("TXT_SpellcastingAbility"), CurrentCharacterData.SpellcastingAbility);
    SetTextField(TEXT("TXT_SpellSaveDC"), FString::FromInt(CurrentCharacterData.SpellSaveDC));
    SetTextField(TEXT("TXT_SpellAttackBonus"), FString::FromInt(CurrentCharacterData.SpellAttackBonus));
}

void UForgeCharacterEditorWidget::RefreshClassFeatures()
{
    UScrollBox* ScrollBox = Cast<UScrollBox>(
        GetWidgetFromName(TEXT("SB_ClassFeatures")));

    if (!ScrollBox)
        return;

    ScrollBox->ClearChildren();

    for (const ForgeCharacterFeature& Feature : CurrentCharacterData.ClassFeatures)
    {
        UTextBlock* Entry = NewObject<UTextBlock>(this);

        FString EntryText = FString::Printf(
            TEXT("%s — %s, pg. %d"),
            *Feature.Name,
            *Feature.Source,
            Feature.Page
        );

        Entry->SetText(FText::FromString(EntryText));
        ScrollBox->AddChild(Entry);
    }
}
void UForgeCharacterEditorWidget::RefreshSpeciesFeatures()
{
    UScrollBox* ScrollBox = Cast<UScrollBox>(
        GetWidgetFromName(TEXT("SB_SpeciesFeatures")));

    if (!ScrollBox)
        return;

    ScrollBox->ClearChildren();

    for (const ForgeCharacterFeature& Feature : CurrentCharacterData.SpeciesFeatures)
    {
        UTextBlock* Entry = NewObject<UTextBlock>(this);

        FString EntryText = FString::Printf(
            TEXT("%s — %s, pg. %d"),
            *Feature.Name,
            *Feature.Source,
            Feature.Page
        );

        Entry->SetText(FText::FromString(EntryText));
        ScrollBox->AddChild(Entry);
    }
}
void UForgeCharacterEditorWidget::RefreshFeats()
{
    UScrollBox* ScrollBox = Cast<UScrollBox>(
        GetWidgetFromName(TEXT("SB_Feats")));

    if (!ScrollBox)
        return;

    ScrollBox->ClearChildren();

    for (const ForgeCharacterFeature& Feature : CurrentCharacterData.Feats)
    {
        UTextBlock* Entry = NewObject<UTextBlock>(this);

        FString EntryText = FString::Printf(
            TEXT("%s — %s, pg. %d"),
            *Feature.Name,
            *Feature.Source,
            Feature.Page
        );

        Entry->SetText(FText::FromString(EntryText));
        ScrollBox->AddChild(Entry);
    }
}
void UForgeCharacterEditorWidget::RefreshSpells()
{
    UScrollBox* ScrollBox = Cast<UScrollBox>(
        GetWidgetFromName(TEXT("SB_SpellList")));

    if (!ScrollBox)
        return;

    ScrollBox->ClearChildren();

    TArray<ForgeCharacterSpell> SortedSpells = CurrentCharacterData.Spells;

    SortedSpells.Sort([](const ForgeCharacterSpell& A, const ForgeCharacterSpell& B)
        {
            if (A.SpellLevel != B.SpellLevel)
            {
                return A.SpellLevel < B.SpellLevel;
            }

            return A.Name.Compare(B.Name, ESearchCase::IgnoreCase) < 0;
        });

    for (const ForgeCharacterSpell& Spell : SortedSpells)
    {
        UTextBlock* Entry = NewObject<UTextBlock>(this);

        FString EntryText = FString::Printf(
            TEXT("%s — %s (Level %d)"),
            *Spell.Name,
            *Spell.Type,
            Spell.SpellLevel
        );

        Entry->SetText(FText::FromString(EntryText));
        ScrollBox->AddChild(Entry);
    }
}
void UForgeCharacterEditorWidget::RefreshInventory()
{
    UScrollBox* ScrollBox = Cast<UScrollBox>(
        GetWidgetFromName(TEXT("SB_InventoryList")));

    if (!ScrollBox)
        return;

    ScrollBox->ClearChildren();

    for (const ForgeInventoryItem& Item : CurrentCharacterData.Inventory)
    {
        UTextBlock* ItemText = NewObject<UTextBlock>(this);

        if (ItemText)
        {
            ItemText->SetText(FText::FromString(
                FString::Printf(
                    TEXT("%s  |  Quantity: %d  |  Weight: %.2f lbs"),
                    *Item.ItemName,
                    Item.Quantity,
                    Item.Weight
                )
            ));

            ScrollBox->AddChild(ItemText);
        }
    }
}

void UForgeCharacterEditorWidget::AddClassFeature()
{
    UEditableTextBox* ClassFeatureName = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_ClassFeatureName")));

    UEditableTextBox* ClassFeatureSource = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_ClassFeatureSource")));

    UEditableTextBox* ClassFeaturePage = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_ClassFeaturePage")));

    if (!ClassFeatureName || !ClassFeatureSource || !ClassFeaturePage)
        return;

    FString Name = ClassFeatureName->GetText().ToString();
    FString Source = ClassFeatureSource->GetText().ToString();
    int32 Page = FCString::Atoi(*ClassFeaturePage->GetText().ToString());

    if (Name.IsEmpty() || Source.IsEmpty() || Page <= 0)
        return;

    ForgeCharacterFeature NewFeature;
    NewFeature.Name = Name;
    NewFeature.Source = Source;
    NewFeature.Page = Page;

    CurrentCharacterData.ClassFeatures.Add(NewFeature);

    ClassFeatureName->SetText(FText::GetEmpty());
    ClassFeatureSource->SetText(FText::GetEmpty());
    ClassFeaturePage->SetText(FText::GetEmpty());

    RefreshClassFeatures();
}

void UForgeCharacterEditorWidget::AddSpeciesFeature()
{
    UEditableTextBox* SpeciesFeatureName = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_SpeciesFeatureName")));

    UEditableTextBox* SpeciesFeatureSource = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_SpeciesFeatureSource")));

    UEditableTextBox* SpeciesFeaturePage = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_SpeciesFeaturePage")));

    if (!SpeciesFeatureName || !SpeciesFeatureSource || !SpeciesFeaturePage)
        return;

    FString Name = SpeciesFeatureName->GetText().ToString();
    FString Source = SpeciesFeatureSource->GetText().ToString();
    int32 Page = FCString::Atoi(*SpeciesFeaturePage->GetText().ToString());

    if (Name.IsEmpty() || Source.IsEmpty() || Page <= 0)
        return;

    ForgeCharacterFeature NewFeature;
    NewFeature.Name = Name;
    NewFeature.Source = Source;
    NewFeature.Page = Page;

    CurrentCharacterData.SpeciesFeatures.Add(NewFeature);

    SpeciesFeatureName->SetText(FText::GetEmpty());
    SpeciesFeatureSource->SetText(FText::GetEmpty());
    SpeciesFeaturePage->SetText(FText::GetEmpty());

    RefreshSpeciesFeatures();
}

void UForgeCharacterEditorWidget::AddFeat()
{
    UEditableTextBox* FeatName = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_FeatsName")));

    UEditableTextBox* FeatSource = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_FeatsSource")));

    UEditableTextBox* FeatPage = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_FeatsPage")));

    if (!FeatName || !FeatSource || !FeatPage)
        return;

    FString Name = FeatName->GetText().ToString();
    FString Source = FeatSource->GetText().ToString();
    int32 Page = FCString::Atoi(*FeatPage->GetText().ToString());

    if (Name.IsEmpty() || Source.IsEmpty() || Page <= 0)
        return;

    ForgeCharacterFeature NewFeature;
    NewFeature.Name = Name;
    NewFeature.Source = Source;
    NewFeature.Page = Page;

    CurrentCharacterData.Feats.Add(NewFeature);

    FeatName->SetText(FText::GetEmpty());
    FeatSource->SetText(FText::GetEmpty());
    FeatPage->SetText(FText::GetEmpty());

    RefreshFeats();
}

void UForgeCharacterEditorWidget::AddSpell()
{
    UEditableTextBox* SpellName = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_SpellName")));

    UEditableTextBox* SpellType = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_SpellType")));

    UEditableTextBox* SpellLevel = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_SpellLevel")));

    if (!SpellName || !SpellType || !SpellLevel)
        return;

    FString Name = SpellName->GetText().ToString();
    FString Type = SpellType->GetText().ToString();
    FString LevelText = SpellLevel->GetText().ToString();

    int32 SpellLevelValue = FCString::Atoi(*LevelText);

    if (Name.IsEmpty() || Type.IsEmpty() ||
        SpellLevelValue < 0 || SpellLevelValue > 9)
        return;

    ForgeCharacterSpell NewSpell;
    NewSpell.Name = Name;
    NewSpell.Type = Type;
    NewSpell.SpellLevel = SpellLevelValue;

    CurrentCharacterData.Spells.Add(NewSpell);

    SpellName->SetText(FText::GetEmpty());
    SpellType->SetText(FText::GetEmpty());
    SpellLevel->SetText(FText::GetEmpty());

    RefreshSpells();
}

void UForgeCharacterEditorWidget::AddInventoryItem()
{
    UEditableTextBox* ItemName = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_ItemName")));

    UEditableTextBox* ItemQuantity = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_ItemQuantity")));

    UEditableTextBox* ItemWeight = Cast<UEditableTextBox>(
        GetWidgetFromName(TEXT("TXT_ItemWeight")));

    if (!ItemName || !ItemQuantity || !ItemWeight)
        return;

    FString Name = ItemName->GetText().ToString();
    FString QuantityText = ItemQuantity->GetText().ToString();
    FString WeightText = ItemWeight->GetText().ToString();

    int32 QuantityValue = FCString::Atoi(*QuantityText);
    float WeightValue = FCString::Atof(*WeightText);

    if (Name.IsEmpty() || QuantityValue < 1 || WeightValue < 0.0f)
        return;

    ForgeInventoryItem NewItem;
    NewItem.ItemName = Name;
    NewItem.Quantity = QuantityValue;
    NewItem.Weight = WeightValue;

    CurrentCharacterData.Inventory.Add(NewItem);

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Inventory now contains %d items. Added: %s"),
        CurrentCharacterData.Inventory.Num(),
        *NewItem.ItemName
    );

    ItemName->SetText(FText::GetEmpty());
    ItemQuantity->SetText(FText::GetEmpty());
    ItemWeight->SetText(FText::GetEmpty());

    RefreshInventory();
}

void UForgeCharacterEditorWidget::RefreshCurrency()
{
    const TCHAR* CurrencyNames[] =
    {
        TEXT("TXT_Copper"),
        TEXT("TXT_Silver"),
        TEXT("TXT_Electrum"),
        TEXT("TXT_Gold"),
        TEXT("TXT_Platinum")
    };

    const int32 CurrencyValues[] =
    {
        CurrentCharacterData.CopperPieces,
        CurrentCharacterData.SilverPieces,
        CurrentCharacterData.ElectrumPieces,
        CurrentCharacterData.GoldPieces,
        CurrentCharacterData.PlatinumPieces
    };

    for (int32 i = 0; i < 5; ++i)
    {
        if (UEditableTextBox* CurrencyBox = Cast<UEditableTextBox>(
            GetWidgetFromName(CurrencyNames[i])))
        {
            CurrencyBox->SetText(
                FText::AsNumber(CurrencyValues[i]));
        }
    }
}
void UForgeCharacterEditorWidget::UpdateCurrencyFromUI()
{
    if (UEditableTextBox* CopperBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Copper"))))
    {
        CurrentCharacterData.CopperPieces =
            FCString::Atoi(*CopperBox->GetText().ToString());
    }

    if (UEditableTextBox* SilverBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Silver"))))
    {
        CurrentCharacterData.SilverPieces =
            FCString::Atoi(*SilverBox->GetText().ToString());
    }

    if (UEditableTextBox* ElectrumBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Electrum"))))
    {
        CurrentCharacterData.ElectrumPieces =
            FCString::Atoi(*ElectrumBox->GetText().ToString());
    }

    if (UEditableTextBox* GoldBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Gold"))))
    {
        CurrentCharacterData.GoldPieces =
            FCString::Atoi(*GoldBox->GetText().ToString());
    }

    if (UEditableTextBox* PlatinumBox =
        Cast<UEditableTextBox>(GetWidgetFromName(TEXT("TXT_Platinum"))))
    {
        CurrentCharacterData.PlatinumPieces =
            FCString::Atoi(*PlatinumBox->GetText().ToString());
    }
}