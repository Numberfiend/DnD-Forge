#include "ForgePlayerController.h"
#include "ForgeCharacterEntryWidget.h"
#include "CharacterFileManager.h"
#include "Components/EditableTextBox.h"
#include "Components/UniformGridPanel.h"
#include "Components/MultiLineEditableTextBox.h"
#include "Components/TextBlock.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
#include "Components/ScrollBox.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "LevelSequencePlayer.h"
#include "Kismet/GameplayStatics.h"
#include "LevelSequenceActor.h"
#include "EngineUtils.h"
#include "Kismet/KismetSystemLibrary.h"

void AForgePlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (!IsLocalController())
    {
        return;
    }

    FString CurrentLevel = UGameplayStatics::GetCurrentLevelName(this, true);

    UE_LOG(LogTemp, Warning, TEXT("Current Level: %s"), *CurrentLevel);
    UE_LOG(LogTemp, Warning, TEXT("Title Screen Class: %s"),
        TitleScreenClass ? *TitleScreenClass->GetName() : TEXT("NOT ASSIGNED"));

    UE_LOG(LogTemp, Warning, TEXT("Main Hub Class: %s"),
        MainHubClass ? *MainHubClass->GetName() : TEXT("NOT ASSIGNED"));

    if (CurrentLevel == TEXT("L_TitleScreen"))
    {
        SetCurrentWidget(TitleScreenClass);
        bShowingTitleScreen = true;
    }
    else if (CurrentLevel == TEXT("L_MainHub"))
    {
        bShowingTitleScreen = false;
        SetMenuCamera(FName(TEXT("HubMenuCamera")));
        ShowMainHub();
    }

    FInputModeGameAndUI InputMode;
    InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
    SetInputMode(InputMode);
    bShowMouseCursor = true;

}

ACameraActor* AForgePlayerController::FindMenuCamera(FName CameraTag)
{
    TArray<AActor*> FoundActors;

    UGameplayStatics::GetAllActorsWithTag(
        GetWorld(),
        CameraTag,
        FoundActors
    );

    if (FoundActors.Num() > 0)
    {
        return Cast<ACameraActor>(FoundActors[0]);
    }

    UE_LOG(
        LogTemp,
        Error,
        TEXT("Could not find camera with tag: %s"),
        *CameraTag.ToString()
    );

    return nullptr;
}

bool AForgePlayerController::InputKey(const FInputKeyEventArgs& Params)
{
    if (bShowingTitleScreen && Params.Event == IE_Pressed)
    {
        UGameplayStatics::OpenLevel(
            this,
            FName(TEXT("L_MainHub"))
        );

        return true;
    }

    return Super::InputKey(Params);
}

void AForgePlayerController::ShowMainHub()
{
    if (!MainHubClass)
    {
        UE_LOG(LogTemp, Error, TEXT("MainHubClass is not assigned!"));
        return;
    }
    SetMenuCamera(FName(TEXT("HubMenuCamera")));

    SetCurrentWidget(MainHubClass);
    bShowingTitleScreen = false;

    UE_LOG(LogTemp, Warning, TEXT("Main Hub displayed!"));
}

void AForgePlayerController::ShowCharacterWorkshop()
{
    if (CurrentWidget)
    {
        CurrentWidget->RemoveFromParent();
        CurrentWidget = nullptr;
    }

    PlayHubToWorkshopSequence();
}

void AForgePlayerController::SetCurrentWidget(
    TSubclassOf<UUserWidget> WidgetClass
)
{
    if (!WidgetClass)
    {
        return;
    }

    // Remove previous widget
    if (CurrentWidget)
    {
        CurrentWidget->RemoveFromParent();
        CurrentWidget = nullptr;
    }

    // Create new widget
    CurrentWidget = CreateWidget<UUserWidget>(
        this,
        WidgetClass
    );

    if (CurrentWidget)
    {
        CurrentWidget->AddToViewport();
        if (WidgetClass == MainHubClass)
        {
            UButton* WorkshopButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(
                    TEXT("BTN_CharacterWorkshop")
                )
            );
            if (WorkshopButton)
            {
                WorkshopButton->OnClicked.AddDynamic(this,
                    &AForgePlayerController::ShowCharacterWorkshop);
            }

            UButton* ExitButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(
                    TEXT("BTN_Exit")
                )
            );
            if (ExitButton)
            {
                ExitButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::ExitGame);
            }
        }
        if (WidgetClass == CharacterWorkshopClass)
        {
            UButton* BackButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_Return"))
            );

            if (BackButton)
            {
                BackButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::ReturnToMainHub
                );
            }
            else
            {
                UE_LOG(LogTemp, Error, TEXT("Back button not found!"));
            }
        }
        if (WidgetClass == CharacterWorkshopClass)
        {
            UButton* CreateButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_CreateCharacter"))
            );

            if (CreateButton)
            {
                CreateButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::ShowCreateCharacter
                );
            }

            UButton* LoadButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_LoadCharacter"))
            );

            if (LoadButton)
            {
                LoadButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::ShowLoadCharacter
                );
            }
        }

        // Create Character Back button
        if (WidgetClass == CreateCharacterClass)
        {
            UButton* BackButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_BackToWorkshop"))
            );

            if (BackButton)
            {
                BackButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::ReturnToWorkshop
                );
            }
            if (UButton* SaveButton =
                Cast<UButton>(CurrentWidget->GetWidgetFromName(TEXT("BTN_SaveCharacter"))))
            {
                SaveButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::SaveCharacter);
            }

            UButton* LoadButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_LoadCharacter"))
            );

            if (LoadButton)
            {
                LoadButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::ShowLoadCharacter
                );
            }
            if (UButton* AddClassFeatureButton =
                Cast<UButton>(CurrentWidget->GetWidgetFromName(TEXT("BTN_AddClassFeature"))))
            {
                AddClassFeatureButton->OnClicked.AddDynamic(this, &AForgePlayerController::AddClassFeature);
            }

            if (UButton* AddSpeciesFeatureButton =
                Cast<UButton>(CurrentWidget->GetWidgetFromName(TEXT("BTN_AddSpeciesFeature"))))
            {
                AddSpeciesFeatureButton->OnClicked.AddDynamic(this, &AForgePlayerController::AddSpeciesFeature);
            }

            if (UButton* AddFeatButton =
                Cast<UButton>(CurrentWidget->GetWidgetFromName(TEXT("BTN_AddFeat"))))
            {
                AddFeatButton->OnClicked.AddDynamic(this, &AForgePlayerController::AddFeat);
            }

            if (UButton* AddSpellButton =
                Cast<UButton>(CurrentWidget->GetWidgetFromName(TEXT("BTN_AddSpell"))))
            {
                AddSpellButton->OnClicked.AddDynamic(this, &AForgePlayerController::AddSpell);
            }

            if (UButton* AddItemButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_AddItem"))))
            {
                AddItemButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::AddInventoryItem);
                UE_LOG(LogTemp, Error, TEXT("Okay we are trying to add an item"));
                
            }
        }

        // Load Character Back button
        if (WidgetClass == LoadCharacterClass)
        {
            UButton* BackButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_BackToWorkshop"))
            );

            if (BackButton)
            {
                BackButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::ReturnToWorkshop
                );
            }

            UButton* LoadSelectedButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_LoadCharacter"))
            );

            if (LoadSelectedButton)
            {
                LoadSelectedButton->OnClicked.AddDynamic(
                    this,
                    &AForgePlayerController::LoadSelectedCharacter
                );
            }
            
            UUniformGridPanel* CharacterList = Cast<UUniformGridPanel>(
                CurrentWidget->GetWidgetFromName(TEXT("UGP_CharacterList"))
            );

            if (CharacterList)
            {
                CharacterList->ClearChildren();

                TArray<FString> SavedCharacters =
                    CharacterFileManager::GetSavedCharacters();

                int32 CharacterIndex = 0;

                for (const FString& CharacterName : SavedCharacters)
                {
                    if (!CharacterListEntryClass)
                    {
                        UE_LOG(LogTemp, Error,
                            TEXT("CharacterListEntryClass is not assigned!"));
                        break;
                    }

                    UForgeCharacterEntryWidget* EntryWidget =
                        CreateWidget<UForgeCharacterEntryWidget>(
                            this,
                            CharacterListEntryClass
                        );

                    if (EntryWidget)
                    {
                        EntryWidget->SetCharacterName(CharacterName);

                        EntryWidget->OnCharacterSelected.AddDynamic(
                            this,
                            &AForgePlayerController::OnCharacterEntrySelected
                        );

                        int32 Column = CharacterIndex % 3;
                        int32 Row = CharacterIndex / 3;

                        CharacterList->AddChildToUniformGrid(EntryWidget, Row, Column);
                        CharacterIndex++;
                    }
                }
            }
            else
            {
                UE_LOG(LogTemp, Error,
                    TEXT("Could not find SB_CharacterList!"));
            }
        }
        if (WidgetClass == CreateCharacterClass)
        {
            // Species dropdown
            if (UComboBoxString* SpeciesCombo =
                Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Species"))))
            {
                SpeciesCombo->ClearOptions();

                SpeciesCombo->AddOption(TEXT("Aasimar"));
                SpeciesCombo->AddOption(TEXT("Dragonborn"));
                SpeciesCombo->AddOption(TEXT("Dwarf"));
                SpeciesCombo->AddOption(TEXT("Elf"));
                SpeciesCombo->AddOption(TEXT("Gnome"));
                SpeciesCombo->AddOption(TEXT("Goliath"));
                SpeciesCombo->AddOption(TEXT("Halfling"));
                SpeciesCombo->AddOption(TEXT("Human"));
                SpeciesCombo->AddOption(TEXT("Orc"));
                SpeciesCombo->AddOption(TEXT("Tiefling"));
            }

            // Class dropdown
            if (UComboBoxString* ClassCombo =
                Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Class"))))
            {
                ClassCombo->ClearOptions();

                ClassCombo->AddOption(TEXT("Barbarian"));
                ClassCombo->AddOption(TEXT("Bard"));
                ClassCombo->AddOption(TEXT("Cleric"));
                ClassCombo->AddOption(TEXT("Druid"));
                ClassCombo->AddOption(TEXT("Fighter"));
                ClassCombo->AddOption(TEXT("Monk"));
                ClassCombo->AddOption(TEXT("Paladin"));
                ClassCombo->AddOption(TEXT("Ranger"));
                ClassCombo->AddOption(TEXT("Rogue"));
                ClassCombo->AddOption(TEXT("Sorcerer"));
                ClassCombo->AddOption(TEXT("Warlock"));
                ClassCombo->AddOption(TEXT("Wizard"));
            }
            if (UEditableTextBox* NameTextBox =
                Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_CharacterName"))))
            {
                NameTextBox->OnTextChanged.AddDynamic(
                    this, &AForgePlayerController::OnCharacterNameChanged);
            }
            if (UComboBoxString* SpeciesCombo =
                Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Species"))))
            {
                SpeciesCombo->OnSelectionChanged.AddDynamic(
                    this, &AForgePlayerController::OnSpeciesChanged);
            }
            if (UComboBoxString* ClassCombo =
                Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Class"))))
            {
                ClassCombo->OnSelectionChanged.AddDynamic(
                    this, &AForgePlayerController::OnClassChanged);
            }
            if (UEditableTextBox* BackgroundTextBox =
                Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_Background"))))
            {
                BackgroundTextBox->OnTextChanged.AddDynamic(
                    this, &AForgePlayerController::OnBackgroundChanged);
            }

            // Subclass
            if (UEditableTextBox* SubclassTextBox =
                Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_Subclass"))))
            {
                SubclassTextBox->OnTextChanged.AddDynamic(
                    this, &AForgePlayerController::OnSubclassChanged);
            }

            ShowOriginTab();

            //test test test
            if (UEditableTextBox* NameTextBox =
                Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_CharacterName"))))
            {
                NameTextBox->SetText(FText::FromString(CurrentCharacterData.CharacterName));
            }

            if (UComboBoxString* SpeciesCombo =
                Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Species"))))
            {
                SpeciesCombo->SetSelectedOption(CurrentCharacterData.Species);
            }

            if (UComboBoxString* ClassCombo =
                Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Class"))))
            {
                ClassCombo->SetSelectedOption(CurrentCharacterData.Class);
            }

            if (UEditableTextBox* BackgroundTextBox =
                Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_Background"))))
            {
                BackgroundTextBox->SetText(FText::FromString(CurrentCharacterData.Background));
            }

            if (UEditableTextBox* SubclassTextBox =
                Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_Subclass"))))
            {
                SubclassTextBox->SetText(FText::FromString(CurrentCharacterData.Subclass));
            }


            //UI Tabs
            if (UButton* IdentityButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_Origin"))))
            {
                IdentityButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::ShowOriginTab);
            }
            if (UButton* AbilityScoresButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_Abilities"))))
            {
                AbilityScoresButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::ShowAbilityScoresTab
                );
            }
            if (UButton* CombatButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_Combat"))))
            {
                CombatButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::ShowCombatTab);
            }
            if (UButton* FeaturesButton = Cast<UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_Features"))))
            {
                FeaturesButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::ShowFeaturesTab);
                
            }
            if (UButton* SpellButton = Cast <UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_Spells"))))
            {
                SpellButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::ShowSpellTab);
            }
            if (UButton* InventoryButton = Cast <UButton>(
                CurrentWidget->GetWidgetFromName(TEXT("BTN_Inventory"))))
            {
                InventoryButton->OnClicked.AddDynamic(
                    this, &AForgePlayerController::ShowInventoryTab);
            }

            StrengthTextBox = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Strength"))
            );

            StrengthModifierText = Cast<UTextBlock>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_StrengthModifier"))
            );
            DexterityTextBox = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Dexterity"))
            );

            DexterityModifierText = Cast<UTextBlock>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_DexterityModifier"))
            );
            ConstitutionTextBox = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Constitution"))
            );

            ConstitutionModifierText = Cast<UTextBlock>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_ConstitutionModifier"))
            );
            IntelligenceTextBox = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Intelligence"))
            );

            IntelligenceModifierText = Cast<UTextBlock>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_IntelligenceModifier"))
            );
            WisdomTextBox = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Wisdom"))
            );

            WisdomModifierText = Cast<UTextBlock>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_WisdomModifier"))
            );
            CharismaTextBox = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Charisma"))
            );

            CharismaModifierText = Cast<UTextBlock>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_CharismaModifier"))
            );

            StrengthSavingThrowCheckBox = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_Strength")));

            DexteritySavingThrowCheckBox = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_Dexterity")));

            ConstitutionSavingThrowCheckBox = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_Constitution")));

            IntelligenceSavingThrowCheckBox = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_Intelligence")));

            WisdomSavingThrowCheckBox = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_Wisdom")));

            CharismaSavingThrowCheckBox = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_Charisma")));

            StrengthSavingThrowCheckBox->SetIsChecked(
                CurrentCharacterData.SavingThrowProficiencies.Contains(TEXT("Str")));

            DexteritySavingThrowCheckBox->SetIsChecked(
                CurrentCharacterData.SavingThrowProficiencies.Contains(TEXT("Dex")));

            ConstitutionSavingThrowCheckBox->SetIsChecked(
                CurrentCharacterData.SavingThrowProficiencies.Contains(TEXT("Con")));

            IntelligenceSavingThrowCheckBox->SetIsChecked(
                CurrentCharacterData.SavingThrowProficiencies.Contains(TEXT("Int")));

            WisdomSavingThrowCheckBox->SetIsChecked(
                CurrentCharacterData.SavingThrowProficiencies.Contains(TEXT("Wis")));

            CharismaSavingThrowCheckBox->SetIsChecked(
                CurrentCharacterData.SavingThrowProficiencies.Contains(TEXT("Cha")));


            if (StrengthTextBox)
            {
                StrengthTextBox->SetText(FText::AsNumber(CurrentCharacterData.Strength));
                UpdateAbilityScore(StrengthTextBox->GetText(), TEXT("Strength"));
            }

            if (DexterityTextBox)
            {
                DexterityTextBox->SetText(FText::AsNumber(CurrentCharacterData.Dexterity));
                UpdateAbilityScore(DexterityTextBox->GetText(), TEXT("Dexterity"));
            }

            if (ConstitutionTextBox)
            {
                ConstitutionTextBox->SetText(FText::AsNumber(CurrentCharacterData.Constitution));
                UpdateAbilityScore(ConstitutionTextBox->GetText(), TEXT("Constitution"));
            }

            if (IntelligenceTextBox)
            {
                IntelligenceTextBox->SetText(FText::AsNumber(CurrentCharacterData.Intelligence));
                UpdateAbilityScore(IntelligenceTextBox->GetText(), TEXT("Intelligence"));
            }

            if (WisdomTextBox)
            {
                WisdomTextBox->SetText(FText::AsNumber(CurrentCharacterData.Wisdom));
                UpdateAbilityScore(WisdomTextBox->GetText(), TEXT("Wisdom"));
            }
            if (CharismaTextBox)
            {
                CharismaTextBox->SetText(FText::AsNumber(CurrentCharacterData.Charisma));
                UpdateAbilityScore(CharismaTextBox->GetText(), TEXT("Charisma"));
            }

            if (StrengthTextBox)
                StrengthTextBox->OnTextChanged.AddDynamic(this, &AForgePlayerController::OnStrengthChanged);

            if (DexterityTextBox)
                DexterityTextBox->OnTextChanged.AddDynamic(this, &AForgePlayerController::OnDexterityChanged);

            if (ConstitutionTextBox)
                ConstitutionTextBox->OnTextChanged.AddDynamic(this, &AForgePlayerController::OnConstitutionChanged);

            if (IntelligenceTextBox)
                IntelligenceTextBox->OnTextChanged.AddDynamic(this, &AForgePlayerController::OnIntelligenceChanged);

            if (WisdomTextBox)
                WisdomTextBox->OnTextChanged.AddDynamic(this, &AForgePlayerController::OnWisdomChanged);

            if (CharismaTextBox)
                CharismaTextBox->OnTextChanged.AddDynamic(this, &AForgePlayerController::OnCharismaChanged);

            //CombatTextboxes
            Level = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Level"))
            );
            ArmourClass = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_AC"))
            );
            HitPoint = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_HP"))
            );
            HitDie = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_HD"))
            );
            Initiative = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Initiative"))
            );
            Speed = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Speed"))
            );
            Size = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Size"))
            );
            PassivePerception = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_PP"))
            );
            SpellcastingAbility = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SpAb"))
            );
            SpellSaveDC = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SSDC"))
            );
            SpellAttackBonus = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SAB"))
            );
            if (Level)
                Level->SetText(FText::AsNumber(CurrentCharacterData.Level));

            if (ArmourClass)
                ArmourClass->SetText(FText::AsNumber(CurrentCharacterData.ArmourClass));

            if (HitPoint)
                HitPoint->SetText(FText::AsNumber(CurrentCharacterData.MaximumHitPoints));

            if (HitDie)
                HitDie->SetText(FText::FromString(CurrentCharacterData.HitDie));

            if (Initiative)
                Initiative->SetText(FText::AsNumber(CurrentCharacterData.Initiative));

            if (Speed)
                Speed->SetText(FText::AsNumber(CurrentCharacterData.Speed));

            if (Size)
                Size->SetText(FText::FromString(CurrentCharacterData.Size));

            if (PassivePerception)
                PassivePerception->SetText(FText::AsNumber(CurrentCharacterData.PassivePerception));

            if (SpellcastingAbility)
                SpellcastingAbility->SetText(FText::FromString(CurrentCharacterData.SpellcastingAbility));

            if (SpellSaveDC)
                SpellSaveDC->SetText(FText::AsNumber(CurrentCharacterData.SpellSaveDC));

            if (SpellAttackBonus)
                SpellAttackBonus->SetText(FText::AsNumber(CurrentCharacterData.SpellAttackBonus));

            SMW = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_SMW")));
            SRW = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_SRW")));
            MMW = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_MMW")));
            MRW = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_MRW")));
            LightArmour = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_LA")));
            MediumArmour = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_MA")));
            HeavyArmour = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_HA")));
            Shields = Cast<UCheckBox>(
                CurrentWidget->GetWidgetFromName(TEXT("CB_Sh")));

            SMW->SetIsChecked(
                CurrentCharacterData.WeaponProficiencies.Contains(TEXT("Simple Melee Weapons")));
            SRW->SetIsChecked(
                CurrentCharacterData.WeaponProficiencies.Contains(TEXT("Simple Ranged Weapons")));
            MMW->SetIsChecked(
                CurrentCharacterData.WeaponProficiencies.Contains(TEXT("Martial Melee Weapons")));
            MRW->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Martial Ranged Weapons")));
            LightArmour->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Light Armour")));
            MediumArmour->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Medium Armour")));
            HeavyArmour->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Heavy Armour")));
            Shields->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Shields")));

            ClassFeatureName = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_ClassFeatureName")));
            ClassFeatureSource = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_ClassFeatureSource")));
            ClassFeaturePage = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_ClassFeaturePage")));
            ClassFeaturesScrollBox = Cast<UScrollBox>(
                CurrentWidget->GetWidgetFromName(TEXT("SB_ClassFeatures")));

            SpeciesFeatureName = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SpeciesFeatureName")));
            SpeciesFeatureSource = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SpeciesFeatureSource")));
            SpeciesFeaturePage = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SpeciesFeaturePage")));
            SpeciesFeaturesScrollBox = Cast<UScrollBox>(
                CurrentWidget->GetWidgetFromName(TEXT("SB_SpeciesFeatures")));

            FeatName = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_FeatsName")));
            FeatSource = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_FeatsSource")));
            FeatPage = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_FeatsPage")));
            FeatsScrollBox = Cast<UScrollBox>(
                CurrentWidget->GetWidgetFromName(TEXT("SB_Feats")));
            
            //Spell references
            SpellName = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SpellName")));

            SpellType = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SpellType")));

            SpellLevel = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_SpellLevel")));

            SpellsScrollBox = Cast<UScrollBox>(
                CurrentWidget->GetWidgetFromName(TEXT("SB_SpellList")));

            CopperPieces = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Copper")));

            SilverPieces = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Silver")));

            ElectrumPieces = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Electrum")));

            GoldPieces = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Gold")));

            PlatinumPieces = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_Platinum")));
            RefreshCurrency();

            ItemName = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_ItemName")));

            ItemQuantity = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_ItemQuantity")));

            ItemWeight = Cast<UEditableTextBox>(
                CurrentWidget->GetWidgetFromName(TEXT("TXT_ItemWeight")));

            InventoryScrollBox = Cast<UScrollBox>(
                CurrentWidget->GetWidgetFromName(TEXT("SB_InventoryList")));
            RefreshInventory();
        }
    }
}
void AForgePlayerController::ExitGame()
{
    UKismetSystemLibrary::QuitGame(
        this,
        GetWorld()->GetFirstPlayerController(),
        EQuitPreference::Quit,
        false
    );
}

void AForgePlayerController::PlayHubToWorkshopSequence()
{
    if (!HubToWorkshopSequence)
    {
        UE_LOG(LogTemp, Error, TEXT("HubToWorkshopSequence is not assigned!"));
        return;
    }

    ALevelSequenceActor* SequenceActor = nullptr;

    ULevelSequencePlayer* SequencePlayer =
        ULevelSequencePlayer::CreateLevelSequencePlayer(
            GetWorld(),
            HubToWorkshopSequence,
            FMovieSceneSequencePlaybackSettings(),
            SequenceActor
        );

    if (SequencePlayer)
    {
        SequencePlayer->OnFinished.AddDynamic(
            this,
            &AForgePlayerController::OnHubToWorkshopSequenceFinished
        );

        SequencePlayer->Play();
    }
}
void AForgePlayerController::OnHubToWorkshopSequenceFinished()
{
    SetMenuCamera(FName(TEXT("CharacterEditorCamera")));

    if (!CharacterWorkshopClass)
    {
        UE_LOG(LogTemp, Error, TEXT("CharacterWorkshopClass is not assigned!"));
        return;
    }

    SetCurrentWidget(CharacterWorkshopClass);
}
void AForgePlayerController::ReturnToMainHub()
{
    if (CurrentWidget)
    {
        CurrentWidget->RemoveFromParent();
        CurrentWidget = nullptr;
    }

    PlayWorkshopToHubSequence();
}

void AForgePlayerController::PlayWorkshopToHubSequence()
{
    if (!WorkshopToHubSequence)
    {
        UE_LOG(LogTemp, Error, TEXT("WorkshopToHubSequence is not assigned!"));
        return;
    }

    ALevelSequenceActor* SequenceActor = nullptr;

    ULevelSequencePlayer* SequencePlayer =
        ULevelSequencePlayer::CreateLevelSequencePlayer(
            GetWorld(),
            WorkshopToHubSequence,
            FMovieSceneSequencePlaybackSettings(),
            SequenceActor
        );

    if (SequencePlayer)
    {
        SequencePlayer->OnFinished.AddDynamic(
            this,
            &AForgePlayerController::OnWorkshopToHubSequenceFinished
        );

        SequencePlayer->Play();
    }
}

void AForgePlayerController::OnWorkshopToHubSequenceFinished()
{
    SetMenuCamera(FName(TEXT("HubMenuCamera")));
    ShowMainHub();
}

void AForgePlayerController::SetMenuCamera(FName CameraTag)
{
    ACameraActor* Camera = FindMenuCamera(CameraTag);

    if (Camera)
    {
        SetViewTarget(Camera);
    }
}
void AForgePlayerController::ShowCreateCharacter()
{
    if (!CreateCharacterClass)
    {
        UE_LOG(LogTemp, Error, TEXT("CreateCharacterClass is not assigned!"));
        return;
    }

    // Reset character data for a fresh character
    CurrentCharacterData = ForgeCharacterData();

    // Clear any previous selection
    SelectedCharacterName.Empty();

    SetCurrentWidget(CreateCharacterClass);
}

void AForgePlayerController::ShowLoadCharacter()
{
    if (!LoadCharacterClass)
    {
        UE_LOG(LogTemp, Error, TEXT("LoadCharacterClass is not assigned!"));
        return;
    }

    SetCurrentWidget(LoadCharacterClass);
}

void AForgePlayerController::ReturnToWorkshop()
{
    if (!CharacterWorkshopClass)
    {
        UE_LOG(LogTemp, Error, TEXT("CharacterWorkshopClass is not assigned!"));
        return;
    }

    SetCurrentWidget(CharacterWorkshopClass);
}

void AForgePlayerController::OnCharacterNameChanged(const FText& NewText)
{
    CurrentCharacterData.CharacterName = NewText.ToString();
}

void AForgePlayerController::OnSpeciesChanged(
    FString SelectedItem,
    ESelectInfo::Type SelectionType)
{
    CurrentCharacterData.Species = SelectedItem;
}

void AForgePlayerController::OnClassChanged(
    FString SelectedItem,
    ESelectInfo::Type SelectionType)
{
    CurrentCharacterData.Class = SelectedItem;
}
void AForgePlayerController::OnBackgroundChanged(const FText& NewText)
{
    CurrentCharacterData.Background = NewText.ToString();
}

void AForgePlayerController::OnSubclassChanged(const FText& NewText)
{
    CurrentCharacterData.Subclass = NewText.ToString();
}
void AForgePlayerController::SaveCharacter()
{
    if (!CurrentWidget)
    {
        UE_LOG(LogTemp, Error, TEXT("CurrentWidget is null!"));
        return;
    }

    if (UEditableTextBox* NameTextBox =
        Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_CharacterName"))))
    {
        CurrentCharacterData.CharacterName = NameTextBox->GetText().ToString();
    }

    // Read Species
    if (UComboBoxString* SpeciesCombo =
        Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Species"))))
    {
        CurrentCharacterData.Species = SpeciesCombo->GetSelectedOption();
    }

    // Read Class
    if (UComboBoxString* ClassCombo =
        Cast<UComboBoxString>(CurrentWidget->GetWidgetFromName(TEXT("CMB_Class"))))
    {
        CurrentCharacterData.Class = ClassCombo->GetSelectedOption();
    }

    // Read Background
    if (UEditableTextBox* BackgroundTextBox =
        Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_Background"))))
    {
        CurrentCharacterData.Background = BackgroundTextBox->GetText().ToString();
    }

    // Read Subclass
    if (UEditableTextBox* SubclassTextBox =
        Cast<UEditableTextBox>(CurrentWidget->GetWidgetFromName(TEXT("TXT_Subclass"))))
    {
        CurrentCharacterData.Subclass = SubclassTextBox->GetText().ToString();
    }

    // Read Ability Scores
    if (StrengthTextBox)
        CurrentCharacterData.Strength = FCString::Atoi(*StrengthTextBox->GetText().ToString());

    if (DexterityTextBox)
        CurrentCharacterData.Dexterity = FCString::Atoi(*DexterityTextBox->GetText().ToString());

    if (ConstitutionTextBox)
        CurrentCharacterData.Constitution = FCString::Atoi(*ConstitutionTextBox->GetText().ToString());

    if (IntelligenceTextBox)
        CurrentCharacterData.Intelligence = FCString::Atoi(*IntelligenceTextBox->GetText().ToString());

    if (WisdomTextBox)
        CurrentCharacterData.Wisdom = FCString::Atoi(*WisdomTextBox->GetText().ToString());

    if (CharismaTextBox)
        CurrentCharacterData.Charisma = FCString::Atoi(*CharismaTextBox->GetText().ToString());

    CurrentCharacterData.SavingThrowProficiencies.Empty();

    if (StrengthSavingThrowCheckBox && StrengthSavingThrowCheckBox->IsChecked())
    {
        CurrentCharacterData.SavingThrowProficiencies.Add(TEXT("Str"));
    }

    if (DexteritySavingThrowCheckBox && DexteritySavingThrowCheckBox->IsChecked())
    {
        CurrentCharacterData.SavingThrowProficiencies.Add(TEXT("Dex"));
    }

    if (ConstitutionSavingThrowCheckBox && ConstitutionSavingThrowCheckBox->IsChecked())
    {
        CurrentCharacterData.SavingThrowProficiencies.Add(TEXT("Con"));
    }

    if (IntelligenceSavingThrowCheckBox && IntelligenceSavingThrowCheckBox->IsChecked())
    {
        CurrentCharacterData.SavingThrowProficiencies.Add(TEXT("Int"));
    }

    if (WisdomSavingThrowCheckBox && WisdomSavingThrowCheckBox->IsChecked())
    {
        CurrentCharacterData.SavingThrowProficiencies.Add(TEXT("Wis"));
    }

    if (CharismaSavingThrowCheckBox && CharismaSavingThrowCheckBox->IsChecked())
    {
        CurrentCharacterData.SavingThrowProficiencies.Add(TEXT("Cha"));
    }

    //Combat
    if (Level)
        CurrentCharacterData.Level = FCString::Atoi(*Level->GetText().ToString());
    if (ArmourClass)
        CurrentCharacterData.ArmourClass = FCString::Atoi(*ArmourClass->GetText().ToString());
    if (HitPoint)
        CurrentCharacterData.MaximumHitPoints = FCString::Atoi(*HitPoint->GetText().ToString());
    if (HitDie)
        CurrentCharacterData.HitDie = *HitDie->GetText().ToString();
    if (Initiative)
        CurrentCharacterData.Initiative = FCString::Atoi(*Initiative->GetText().ToString());
    if (Speed)
        CurrentCharacterData.Speed = FCString::Atoi(*Speed->GetText().ToString());
    if (Size)
        CurrentCharacterData.Size = *Size->GetText().ToString();
    if (PassivePerception)
        CurrentCharacterData.PassivePerception = FCString::Atoi(*PassivePerception->GetText().ToString());
    if (SpellcastingAbility)
        CurrentCharacterData.SpellcastingAbility = *SpellcastingAbility->GetText().ToString();
    if (SpellSaveDC)
        CurrentCharacterData.SpellSaveDC = FCString::Atoi(*SpellSaveDC->GetText().ToString());
    if (SpellAttackBonus)
        CurrentCharacterData.SpellAttackBonus = FCString::Atoi(*SpellAttackBonus->GetText().ToString());

    CurrentCharacterData.WeaponProficiencies.Empty();
    if (SMW->IsChecked()) 
    {
        CurrentCharacterData.WeaponProficiencies.Add(TEXT("Simple Melee Weapons"));
    }
    if (SRW->IsChecked())
    {
        CurrentCharacterData.WeaponProficiencies.Add(TEXT("Simple Ranged Weapons"));
    }
    if (MMW->IsChecked())
    {
        CurrentCharacterData.WeaponProficiencies.Add(TEXT("Martial Melee Weapons"));
    }
    if (MRW->IsChecked())
    {
        CurrentCharacterData.WeaponProficiencies.Add(TEXT("Martial Ranged Weapons"));
    }

    CurrentCharacterData.ArmourProficiencies.Empty();
    if (LightArmour->IsChecked())
    {
        CurrentCharacterData.ArmourProficiencies.Add(TEXT("Light Armour"));
    }
    if (MediumArmour->IsChecked())
    {
        CurrentCharacterData.ArmourProficiencies.Add(TEXT("Medium Armour"));
    }
    if (HeavyArmour->IsChecked())
    {
        CurrentCharacterData.ArmourProficiencies.Add(TEXT("Heavy Armour"));
    }
    if (Shields->IsChecked())
    {
        CurrentCharacterData.ArmourProficiencies.Add(TEXT("Shields"));
    }

    if (CopperPieces)
        CurrentCharacterData.CopperPieces = FCString::Atoi(*CopperPieces->GetText().ToString());

    if (SilverPieces)
        CurrentCharacterData.SilverPieces = FCString::Atoi(*SilverPieces->GetText().ToString());

    if (ElectrumPieces)
        CurrentCharacterData.ElectrumPieces = FCString::Atoi(*ElectrumPieces->GetText().ToString());

    if (GoldPieces)
        CurrentCharacterData.GoldPieces = FCString::Atoi(*GoldPieces->GetText().ToString());

    if (PlatinumPieces)
        CurrentCharacterData.PlatinumPieces = FCString::Atoi(*PlatinumPieces->GetText().ToString());

    // Validate Character Name
    if (CurrentCharacterData.CharacterName.TrimStartAndEnd().IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("Please enter a character name."));
        return;
    }

    for (const ForgeInventoryItem& Item : CurrentCharacterData.Inventory)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Saving Item: %s | Quantity: %d | Weight: %.2f"),
            *Item.ItemName,
            Item.Quantity,
            Item.Weight
        );
    }

    // Save Character
    FString ErrorMessage;

    if (CharacterFileManager::SaveCharacter(CurrentCharacterData, ErrorMessage))
    {
        UE_LOG(LogTemp, Log, TEXT("Character saved successfully!"));
    }
    else
    {
        UE_LOG(LogTemp, Error, TEXT("Failed to save character: %s"), *ErrorMessage);
    }
}

void AForgePlayerController::RefreshClassFeatures()
{
    if (!ClassFeaturesScrollBox)
        return;

    ClassFeaturesScrollBox->ClearChildren();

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
        ClassFeaturesScrollBox->AddChild(Entry);
    }
}

void AForgePlayerController::RefreshSpeciesFeatures()
{
    if (!SpeciesFeaturesScrollBox)
        return;

    SpeciesFeaturesScrollBox->ClearChildren();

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
        SpeciesFeaturesScrollBox->AddChild(Entry);
    }
}

void AForgePlayerController::RefreshFeats()
{
    if (!FeatsScrollBox)
        return;

    FeatsScrollBox->ClearChildren();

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
        FeatsScrollBox->AddChild(Entry);
    }
}

void AForgePlayerController::RefreshSpells()
{
    if (!SpellsScrollBox)
        return;

    SpellsScrollBox->ClearChildren();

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
        SpellsScrollBox->AddChild(Entry);
    }
}

void AForgePlayerController::RefreshInventory()
{
    if (!InventoryScrollBox)
        return;

    InventoryScrollBox->ClearChildren();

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

            InventoryScrollBox->AddChild(ItemText);
        }
    }
}

void AForgePlayerController::RefreshCurrency()
{
    if (!CopperPieces || !SilverPieces || !ElectrumPieces ||
        !GoldPieces || !PlatinumPieces)
        return;

    CopperPieces->SetText(FText::AsNumber(CurrentCharacterData.CopperPieces));
    SilverPieces->SetText(FText::AsNumber(CurrentCharacterData.SilverPieces));
    ElectrumPieces->SetText(FText::AsNumber(CurrentCharacterData.ElectrumPieces));
    GoldPieces->SetText(FText::AsNumber(CurrentCharacterData.GoldPieces));
    PlatinumPieces->SetText(FText::AsNumber(CurrentCharacterData.PlatinumPieces));
}

void AForgePlayerController::AddClassFeature()
{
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

void AForgePlayerController::AddSpeciesFeature()
{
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

void AForgePlayerController::AddFeat()
{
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

void AForgePlayerController::AddSpell()
{
    if (!SpellName || !SpellType || !SpellLevel)
        return;

    FString Name = SpellName->GetText().ToString();
    FString Type = SpellType->GetText().ToString();
    FString LevelText = SpellLevel->GetText().ToString();

    int32 SpellLevelValue= FCString::Atoi(*LevelText);

    if (Name.IsEmpty() || Type.IsEmpty() || SpellLevelValue < 0 || SpellLevelValue > 9)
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

void AForgePlayerController::AddInventoryItem()
{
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

void AForgePlayerController::OnCharacterEntrySelected(const FString& CharacterName)
{
    // Deselect the previously selected character
    if (SelectedCharacterEntry)
    {
        SelectedCharacterEntry->SetSelected(false);
    }

    SelectedCharacterName = CharacterName;

    // Find the newly selected entry
    if (UUserWidget* Widget = CurrentWidget)
    {
        if (UUniformGridPanel* CharacterList = Cast<UUniformGridPanel>(
            Widget->GetWidgetFromName(TEXT("UGP_CharacterList"))))
        {
            for (UWidget* Child : CharacterList->GetAllChildren())
            {
                UForgeCharacterEntryWidget* Entry =
                    Cast<UForgeCharacterEntryWidget>(Child);

                if (Entry && Entry->GetCharacterName() == CharacterName)
                {
                    SelectedCharacterEntry = Entry;
                    SelectedCharacterEntry->SetSelected(true);
                    break;
                }
            }
        }
    }

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Selected Character: %s"),
        *SelectedCharacterName
    );

}
void AForgePlayerController::LoadSelectedCharacter()
{
    if (SelectedCharacterName.IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("Please select a character first!"));
        return;
    }

    FString ErrorMessage;

    if (CharacterFileManager::LoadCharacter(
        SelectedCharacterName,
        CurrentCharacterData,
        ErrorMessage))
    {
        UE_LOG(
            LogTemp,
            Log,
            TEXT("Character loaded successfully: %s"),
            *SelectedCharacterName
        );
        SetCurrentWidget(CreateCharacterClass);
    }
    else
    {
        UE_LOG(
            LogTemp,
            Error,
            TEXT("Failed to load character: %s"),
            *ErrorMessage
        );
    }
}
void AForgePlayerController::OnStrengthChanged(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Strength"));
}

void AForgePlayerController::OnDexterityChanged(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Dexterity"));
}

void AForgePlayerController::OnConstitutionChanged(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Constitution"));
}

void AForgePlayerController::OnIntelligenceChanged(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Intelligence"));
}

void AForgePlayerController::OnWisdomChanged(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Wisdom"));
}

void AForgePlayerController::OnCharismaChanged(const FText& NewText)
{
    UpdateAbilityScore(NewText, TEXT("Charisma"));
}
void AForgePlayerController::ShowOriginTab()
{
    if (!CurrentWidget)
    {
        return;
    }

    UWidget* OriginPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Origin"));
    UWidget* AbilityScoresPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_AbilityScores"));
    UWidget* CombatPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat"));
    UWidget* CombatPanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_1"));
    UWidget* CombatPanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_2"));

    UWidget* FeaturePanel = CurrentWidget->GetWidgetFromName(TEXT("VB_ClassFeatures"));
    UWidget* FeaturePanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_SpeciesFeatures"));
    UWidget* FeaturePanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Feats"));

    UWidget* FeatureSB = CurrentWidget->GetWidgetFromName(TEXT("SB_ClassFeatures"));
    UWidget* FeatureSB_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpeciesFeatures"));
    UWidget* FeatureSB_2 = CurrentWidget->GetWidgetFromName(TEXT("SB_Feats"));

    UWidget* SpellTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Spells"));
    UWidget* SpellTab_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpellList"));

    UWidget* InventoryTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Inventory"));
    UWidget* InventoryScroll = CurrentWidget->GetWidgetFromName(TEXT("SB_InventoryList"));

    UWidget* Currency = CurrentWidget->GetWidgetFromName(TEXT("VB_Currency"));


    if (OriginPanel)
    {
        OriginPanel->SetVisibility(ESlateVisibility::Visible);
    }

    if (AbilityScoresPanel)
    {
        AbilityScoresPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (CombatPanel)
        CombatPanel->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_1)
        CombatPanel_1->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_2)
        CombatPanel_2->SetVisibility(ESlateVisibility::Collapsed);

    if (FeaturePanel) 
    {
        FeaturePanel->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_1->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_2->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_1->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_2->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (SpellTab) 
    {
        SpellTab->SetVisibility(ESlateVisibility::Collapsed);
        SpellTab_1->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (InventoryTab)
    {
        InventoryTab->SetVisibility(ESlateVisibility::Collapsed);
        InventoryScroll->SetVisibility(ESlateVisibility::Collapsed);
        Currency->SetVisibility(ESlateVisibility::Collapsed);
    }

}
void AForgePlayerController::ShowAbilityScoresTab()
{
    if (!CurrentWidget)
    {
        return;
    }

    UWidget* IdentityPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Origin"));
    UWidget* AbilityScoresPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_AbilityScores"));
    UWidget* CombatPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat"));
    UWidget* CombatPanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_1"));
    UWidget* CombatPanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_2"));

    UWidget* FeaturePanel = CurrentWidget->GetWidgetFromName(TEXT("VB_ClassFeatures"));
    UWidget* FeaturePanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_SpeciesFeatures"));
    UWidget* FeaturePanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Feats"));

    UWidget* FeatureSB = CurrentWidget->GetWidgetFromName(TEXT("SB_ClassFeatures"));
    UWidget* FeatureSB_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpeciesFeatures"));
    UWidget* FeatureSB_2 = CurrentWidget->GetWidgetFromName(TEXT("SB_Feats"));

    UWidget* SpellTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Spells"));
    UWidget* SpellTab_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpellList"));

    UWidget* InventoryTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Inventory"));
    UWidget* InventoryScroll = CurrentWidget->GetWidgetFromName(TEXT("SB_InventoryList"));

    UWidget* Currency = CurrentWidget->GetWidgetFromName(TEXT("VB_Currency"));


    if (IdentityPanel)
    {
        IdentityPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (AbilityScoresPanel)
    {
        AbilityScoresPanel->SetVisibility(ESlateVisibility::Visible);
    }

    if (CombatPanel)
        CombatPanel->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_1)
        CombatPanel_1->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_2)
        CombatPanel_2->SetVisibility(ESlateVisibility::Collapsed);

    if (FeaturePanel)
    {
        FeaturePanel->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_1->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_2->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_1->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_2->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (SpellTab)
    {
        SpellTab->SetVisibility(ESlateVisibility::Collapsed);
        SpellTab_1->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (InventoryTab)
    {
        InventoryTab->SetVisibility(ESlateVisibility::Collapsed);
        InventoryScroll->SetVisibility(ESlateVisibility::Collapsed);
        Currency->SetVisibility(ESlateVisibility::Collapsed);
    }
}
void AForgePlayerController::ShowCombatTab()
{
    if (!CurrentWidget)
    {
        return;
    }

    UWidget* IdentityPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Origin"));
    UWidget* AbilityScoresPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_AbilityScores"));
    UWidget* CombatPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat"));
    UWidget* CombatPanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_1"));
    UWidget* CombatPanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_2"));

    UWidget* FeaturePanel = CurrentWidget->GetWidgetFromName(TEXT("VB_ClassFeatures"));
    UWidget* FeaturePanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_SpeciesFeatures"));
    UWidget* FeaturePanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Feats"));

    UWidget* FeatureSB = CurrentWidget->GetWidgetFromName(TEXT("SB_ClassFeatures"));
    UWidget* FeatureSB_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpeciesFeatures"));
    UWidget* FeatureSB_2 = CurrentWidget->GetWidgetFromName(TEXT("SB_Feats"));

    UWidget* SpellTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Spells"));
    UWidget* SpellTab_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpellList"));

    UWidget* InventoryTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Inventory"));
    UWidget* InventoryScroll = CurrentWidget->GetWidgetFromName(TEXT("SB_InventoryList"));

    UWidget* Currency = CurrentWidget->GetWidgetFromName(TEXT("VB_Currency"));

    if (IdentityPanel)
    {
        IdentityPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (AbilityScoresPanel)
    {
        AbilityScoresPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (CombatPanel)
        CombatPanel->SetVisibility(ESlateVisibility::Visible);

    if (CombatPanel_1)
        CombatPanel_1->SetVisibility(ESlateVisibility::Visible);

    if (CombatPanel_2)
        CombatPanel_2->SetVisibility(ESlateVisibility::Visible);

    if (FeaturePanel)
    {
        FeaturePanel->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_1->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_2->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_1->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_2->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (SpellTab)
    {
        SpellTab->SetVisibility(ESlateVisibility::Collapsed);
        SpellTab_1->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (InventoryTab)
    {
        InventoryTab->SetVisibility(ESlateVisibility::Collapsed);
        InventoryScroll->SetVisibility(ESlateVisibility::Collapsed);
        Currency->SetVisibility(ESlateVisibility::Collapsed);
    }
}

void AForgePlayerController::ShowFeaturesTab() 
{
    if (!CurrentWidget)
    {
        return;
    }

    UWidget* IdentityPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Origin"));
    UWidget* AbilityScoresPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_AbilityScores"));
    UWidget* CombatPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat"));
    UWidget* CombatPanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_1"));
    UWidget* CombatPanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_2"));

    UWidget* FeaturePanel = CurrentWidget->GetWidgetFromName(TEXT("VB_ClassFeatures"));
    UWidget* FeaturePanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_SpeciesFeatures"));
    UWidget* FeaturePanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Feats"));

    UWidget* FeatureSB = CurrentWidget->GetWidgetFromName(TEXT("SB_ClassFeatures"));
    UWidget* FeatureSB_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpeciesFeatures"));
    UWidget* FeatureSB_2 = CurrentWidget->GetWidgetFromName(TEXT("SB_Feats"));

    UWidget* SpellTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Spells"));
    UWidget* SpellTab_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpellList"));

    UWidget* InventoryTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Inventory"));
    UWidget* InventoryScroll = CurrentWidget->GetWidgetFromName(TEXT("SB_InventoryList"));

    UWidget* Currency = CurrentWidget->GetWidgetFromName(TEXT("VB_Currency"));

    if (IdentityPanel)
    {
        IdentityPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (AbilityScoresPanel)
    {
        AbilityScoresPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (CombatPanel)
        CombatPanel->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_1)
        CombatPanel_1->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_2)
        CombatPanel_2->SetVisibility(ESlateVisibility::Collapsed);

    if (FeaturePanel)
    {
        FeaturePanel->SetVisibility(ESlateVisibility::Visible);
        FeaturePanel_1->SetVisibility(ESlateVisibility::Visible);
        FeaturePanel_2->SetVisibility(ESlateVisibility::Visible);
        FeatureSB->SetVisibility(ESlateVisibility::Visible);
        FeatureSB_1->SetVisibility(ESlateVisibility::Visible);
        FeatureSB_2->SetVisibility(ESlateVisibility::Visible);
    }

    if (SpellTab)
    {
        SpellTab->SetVisibility(ESlateVisibility::Collapsed);
        SpellTab_1->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (InventoryTab)
    {
        InventoryTab->SetVisibility(ESlateVisibility::Collapsed);
        InventoryScroll->SetVisibility(ESlateVisibility::Collapsed);
        Currency->SetVisibility(ESlateVisibility::Collapsed);
    }
    RefreshClassFeatures();
    RefreshSpeciesFeatures();
    RefreshFeats();
}

void AForgePlayerController::ShowInventoryTab()
{
    if (!CurrentWidget)
    {
        return;
    }

    UWidget* IdentityPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Origin"));
    UWidget* AbilityScoresPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_AbilityScores"));
    UWidget* CombatPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat"));
    UWidget* CombatPanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_1"));
    UWidget* CombatPanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_2"));

    UWidget* FeaturePanel = CurrentWidget->GetWidgetFromName(TEXT("VB_ClassFeatures"));
    UWidget* FeaturePanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_SpeciesFeatures"));
    UWidget* FeaturePanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Feats"));

    UWidget* FeatureSB = CurrentWidget->GetWidgetFromName(TEXT("SB_ClassFeatures"));
    UWidget* FeatureSB_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpeciesFeatures"));
    UWidget* FeatureSB_2 = CurrentWidget->GetWidgetFromName(TEXT("SB_Feats"));

    UWidget* SpellTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Spells"));
    UWidget* SpellTab_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpellList"));

    UWidget* InventoryTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Inventory"));
    UWidget* InventoryScroll = CurrentWidget->GetWidgetFromName(TEXT("SB_InventoryList"));

    UWidget* Currency = CurrentWidget->GetWidgetFromName(TEXT("VB_Currency"));

    if (IdentityPanel)
    {
        IdentityPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (AbilityScoresPanel)
    {
        AbilityScoresPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (CombatPanel)
        CombatPanel->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_1)
        CombatPanel_1->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_2)
        CombatPanel_2->SetVisibility(ESlateVisibility::Collapsed);

    if (FeaturePanel)
    {
        FeaturePanel->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_1->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_2->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_1->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_2->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (SpellTab)
    {
        SpellTab->SetVisibility(ESlateVisibility::Collapsed);
        SpellTab_1->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (InventoryTab) 
    {
        InventoryTab->SetVisibility(ESlateVisibility::Visible);
        InventoryScroll->SetVisibility(ESlateVisibility::Visible);
        Currency->SetVisibility(ESlateVisibility::Visible);
    }
    RefreshInventory();
    
}

void AForgePlayerController::ShowSpellTab()
{
    if (!CurrentWidget)
    {
        return;
    }

    UWidget* IdentityPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Origin"));
    UWidget* AbilityScoresPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_AbilityScores"));
    UWidget* CombatPanel = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat"));
    UWidget* CombatPanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_1"));
    UWidget* CombatPanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Combat_2"));

    UWidget* FeaturePanel = CurrentWidget->GetWidgetFromName(TEXT("VB_ClassFeatures"));
    UWidget* FeaturePanel_1 = CurrentWidget->GetWidgetFromName(TEXT("VB_SpeciesFeatures"));
    UWidget* FeaturePanel_2 = CurrentWidget->GetWidgetFromName(TEXT("VB_Feats"));

    UWidget* FeatureSB = CurrentWidget->GetWidgetFromName(TEXT("SB_ClassFeatures"));
    UWidget* FeatureSB_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpeciesFeatures"));
    UWidget* FeatureSB_2 = CurrentWidget->GetWidgetFromName(TEXT("SB_Feats"));

    UWidget* SpellTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Spells"));
    UWidget* SpellTab_1 = CurrentWidget->GetWidgetFromName(TEXT("SB_SpellList"));

    UWidget* InventoryTab = CurrentWidget->GetWidgetFromName(TEXT("VB_Inventory"));
    UWidget* InventoryScroll = CurrentWidget->GetWidgetFromName(TEXT("SB_InventoryList"));

    UWidget* Currency = CurrentWidget->GetWidgetFromName(TEXT("VB_Currency"));

    if (IdentityPanel)
    {
        IdentityPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (AbilityScoresPanel)
    {
        AbilityScoresPanel->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (CombatPanel)
        CombatPanel->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_1)
        CombatPanel_1->SetVisibility(ESlateVisibility::Collapsed);

    if (CombatPanel_2)
        CombatPanel_2->SetVisibility(ESlateVisibility::Collapsed);
        CombatPanel_2->SetVisibility(ESlateVisibility::Collapsed);

    if (FeaturePanel)
    {
        FeaturePanel->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_1->SetVisibility(ESlateVisibility::Collapsed);
        FeaturePanel_2->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_1->SetVisibility(ESlateVisibility::Collapsed);
        FeatureSB_2->SetVisibility(ESlateVisibility::Collapsed);
    }

    if (SpellTab)
    {
        SpellTab->SetVisibility(ESlateVisibility::Visible);
        SpellTab_1->SetVisibility(ESlateVisibility::Visible);
    }

    if (InventoryTab)
    {
        InventoryTab->SetVisibility(ESlateVisibility::Collapsed);
        InventoryScroll->SetVisibility(ESlateVisibility::Collapsed);
        Currency->SetVisibility(ESlateVisibility::Collapsed);
    }
    RefreshSpells();
}
void AForgePlayerController::UpdateAbilityScore(
    const FText& NewText,
    const FString& AbilityName)
{
    const int32 NewValue = FCString::Atoi(*NewText.ToString());

    int32* Score = nullptr;
    UTextBlock* ModifierText = nullptr;

    if (AbilityName == TEXT("Strength"))
    {
        Score = &CurrentCharacterData.Strength;
        ModifierText = StrengthModifierText;
    }
    else if (AbilityName == TEXT("Dexterity"))
    {
        Score = &CurrentCharacterData.Dexterity;
        ModifierText = DexterityModifierText;
    }
    else if (AbilityName == TEXT("Constitution"))
    {
        Score = &CurrentCharacterData.Constitution;
        ModifierText = ConstitutionModifierText;
    }
    else if (AbilityName == TEXT("Intelligence"))
    {
        Score = &CurrentCharacterData.Intelligence;
        ModifierText = IntelligenceModifierText;
    }
    else if (AbilityName == TEXT("Wisdom"))
    {
        Score = &CurrentCharacterData.Wisdom;
        ModifierText = WisdomModifierText;
    }
    else if (AbilityName == TEXT("Charisma"))
    {
        Score = &CurrentCharacterData.Charisma;
        ModifierText = CharismaModifierText;
    }

    if (!Score || !ModifierText)
    {
        UE_LOG(LogTemp, Warning,
            TEXT("Ability: %s | Score Found: %s | Modifier Found: %s"),
            *AbilityName,
            Score ? TEXT("YES") : TEXT("NO"),
            ModifierText ? TEXT("YES") : TEXT("NO")
        );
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