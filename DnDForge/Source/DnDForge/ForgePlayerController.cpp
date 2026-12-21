#include "ForgePlayerController.h"
#include "ForgeCharacterEntryWidget.h"
#include "CharacterFileManager.h"
#include "Components/EditableTextBox.h"
#include "Components/UniformGridPanel.h"
#include "Components/MultiLineEditableTextBox.h"
#include "ForgeCharacterEditorWidget.h"
#include "Components/TextBlock.h"
#include "Components/CheckBox.h"
#include "Components/ComboBoxString.h"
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
            if (UForgeCharacterEditorWidget* CharacterEditor =
                Cast<UForgeCharacterEditorWidget>(CurrentWidget))
            {
                CharacterEditor->SetCharacterData(CurrentCharacterData);
                CharacterEditor->RefreshIdentity();
            }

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
                CurrentCharacterData.WeaponProficiencies.Contains(TEXT("Martial Ranged Weapons")));
            LightArmour->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Light Armour")));
            MediumArmour->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Medium Armour")));
            HeavyArmour->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Heavy Armour")));
            Shields->SetIsChecked(
                CurrentCharacterData.ArmourProficiencies.Contains(TEXT("Shields")));

           
            if (UForgeCharacterEditorWidget* CharacterEditor =
                Cast<UForgeCharacterEditorWidget>(CurrentWidget))
            {
                CharacterEditor->RefreshCurrency();
            }
           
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


    // Validate Character Name
    if (CurrentCharacterData.CharacterName.TrimStartAndEnd().IsEmpty())
    {
        UE_LOG(LogTemp, Warning, TEXT("Please enter a character name."));
        return;
    }

    if (UForgeCharacterEditorWidget* CharacterEditor =
        Cast<UForgeCharacterEditorWidget>(CurrentWidget))
    {
        CharacterEditor->UpdateCurrencyFromUI();

        const ForgeCharacterData& EditorData =
            CharacterEditor->GetCharacterData();

        CurrentCharacterData.CharacterName = EditorData.CharacterName;
        CurrentCharacterData.Species = EditorData.Species;
        CurrentCharacterData.Class = EditorData.Class;
        CurrentCharacterData.Background = EditorData.Background;
        CurrentCharacterData.Subclass = EditorData.Subclass;

        CurrentCharacterData.ClassFeatures = EditorData.ClassFeatures;
        CurrentCharacterData.SpeciesFeatures = EditorData.SpeciesFeatures;
        CurrentCharacterData.Feats = EditorData.Feats;
        CurrentCharacterData.Spells = EditorData.Spells;
        CurrentCharacterData.Inventory = EditorData.Inventory;

        CurrentCharacterData.CopperPieces = EditorData.CopperPieces;
        CurrentCharacterData.SilverPieces = EditorData.SilverPieces;
        CurrentCharacterData.ElectrumPieces = EditorData.ElectrumPieces;
        CurrentCharacterData.GoldPieces = EditorData.GoldPieces;
        CurrentCharacterData.PlatinumPieces = EditorData.PlatinumPieces;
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