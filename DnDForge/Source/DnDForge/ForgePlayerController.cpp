#include "ForgePlayerController.h"
#include "ForgeCharacterEntryWidget.h"
#include "CharacterFileManager.h"
#include "Components/EditableTextBox.h"
#include "Components/UniformGridPanel.h"
#include "Components/MultiLineEditableTextBox.h"
#include "ForgeCharacterEditorWidget.h"
#include "Components/TextBlock.h"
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
           
            if (UForgeCharacterEditorWidget* CharacterEditor =
                Cast<UForgeCharacterEditorWidget>(CurrentWidget))
            {
                CharacterEditor->RefreshIdentity();
                CharacterEditor->RefreshAbilityScores();
                CharacterEditor->RefreshSavingThrowCheckboxes();
                CharacterEditor->RefreshWeaponAndArmourProficiencies();
                CharacterEditor->RefreshCombatFields();
            }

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

    //Validate Character Name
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

        CurrentCharacterData.Strength = EditorData.Strength;
        CurrentCharacterData.Dexterity = EditorData.Dexterity;
        CurrentCharacterData.Constitution = EditorData.Constitution;
        CurrentCharacterData.Intelligence = EditorData.Intelligence;
        CurrentCharacterData.Wisdom = EditorData.Wisdom;
        CurrentCharacterData.Charisma = EditorData.Charisma;

        CurrentCharacterData.SavingThrowProficiencies = EditorData.SavingThrowProficiencies;

        CurrentCharacterData.WeaponProficiencies = EditorData.WeaponProficiencies;
        CurrentCharacterData.ArmourProficiencies = EditorData.ArmourProficiencies;

        CurrentCharacterData.Level = EditorData.Level;
        CurrentCharacterData.ArmourClass = EditorData.ArmourClass;
        CurrentCharacterData.MaximumHitPoints = EditorData.MaximumHitPoints;
        CurrentCharacterData.HitDie = EditorData.HitDie;
        CurrentCharacterData.Initiative = EditorData.Initiative;
        CurrentCharacterData.Speed = EditorData.Speed;
        CurrentCharacterData.Size = EditorData.Size;
        CurrentCharacterData.PassivePerception = EditorData.PassivePerception;
        CurrentCharacterData.SpellcastingAbility = EditorData.SpellcastingAbility;
        CurrentCharacterData.SpellSaveDC = EditorData.SpellSaveDC;
        CurrentCharacterData.SpellAttackBonus = EditorData.SpellAttackBonus;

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

