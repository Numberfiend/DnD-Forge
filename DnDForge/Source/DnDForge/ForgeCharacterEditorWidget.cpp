#include "ForgeCharacterEditorWidget.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/EditableTextBox.h"
#include "Components/ComboBoxString.h"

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