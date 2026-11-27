#include "ForgePlayerController.h"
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
