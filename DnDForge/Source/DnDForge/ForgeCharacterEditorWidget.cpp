#include "ForgeCharacterEditorWidget.h"
#include "Components/ScrollBox.h"
#include "Components/TextBlock.h"
#include "Components/EditableTextBox.h"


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

    //Origin
    SetPanelVisibility(TEXT("VB_Origin"), TEXT("Origin"));

    //Ability Scores
    SetPanelVisibility(TEXT("VB_AbilityScores"), TEXT("AbilityScores"));

    //Combat
    SetPanelVisibility(TEXT("VB_Combat"), TEXT("Combat"));
    SetPanelVisibility(TEXT("VB_Combat_1"), TEXT("Combat"));
    SetPanelVisibility(TEXT("VB_Combat_2"), TEXT("Combat"));

    //Features
    SetPanelVisibility(TEXT("VB_ClassFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("VB_SpeciesFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("VB_Feats"), TEXT("Features"));

    SetPanelVisibility(TEXT("SB_ClassFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("SB_SpeciesFeatures"), TEXT("Features"));
    SetPanelVisibility(TEXT("SB_Feats"), TEXT("Features"));

    //Spells
    SetPanelVisibility(TEXT("VB_Spells"), TEXT("Spells"));
    SetPanelVisibility(TEXT("SB_SpellList"), TEXT("Spells"));

    //Inventory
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