#include "ForgePlayerController.h"
#include "Blueprint/UserWidget.h"
#include "Components/Button.h"
#include "Kismet/KismetSystemLibrary.h"

void AForgePlayerController::BeginPlay()
{
	Super::BeginPlay();

    if (!IsLocalController())
    {
        return;
    }

    // Display title screen
    if (!TitleScreenClass)
    {
        UE_LOG(LogTemp, Error, TEXT("TitleScreenClass is not assigned!"));
        return;
    }

    SetCurrentWidget(TitleScreenClass);

    bShowingTitleScreen = true;

    // Allow both UI interaction and game input
    FInputModeGameAndUI InputMode;
    InputMode.SetLockMouseToViewportBehavior(
        EMouseLockMode::DoNotLock
    );

    SetInputMode(InputMode);

    bShowMouseCursor = true;
}

bool AForgePlayerController::InputKey(
    const FInputKeyEventArgs& Params
)
{
    // Detect any pressed key or mouse button on title screen
    if (bShowingTitleScreen && Params.Event == IE_Pressed)
    {
        ShowMainHub();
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

    SetCurrentWidget(MainHubClass);

    bShowingTitleScreen = false;

    UE_LOG(LogTemp, Warning, TEXT("Main Hub displayed!"));
}

void AForgePlayerController::ShowCharacterWorkshop()
{
    if (!CharacterWorkshopClass)
    {
        UE_LOG(LogTemp, Error, TEXT("CharacterWorkshopClass is not assigned!"));
        return;
    }

    SetCurrentWidget(CharacterWorkshopClass);

    UE_LOG(LogTemp, Warning, TEXT("Character Workshop displayed!"));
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
