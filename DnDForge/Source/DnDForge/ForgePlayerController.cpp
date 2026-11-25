#include "ForgePlayerController.h"
#include "Blueprint/UserWidget.h"

void AForgePlayerController::BeginPlay()
{
	Super::BeginPlay();

	if (!IsLocalController() || !TitleScreenClass)
	{
		return;
	}

	TitleScreen = CreateWidget<UUserWidget>(this, TitleScreenClass);
	if (TitleScreen)
	{
		TitleScreen->AddToViewport();

		FInputModeUIOnly InputMode;
		InputMode.SetWidgetToFocus(TitleScreen->TakeWidget());
		InputMode.SetLockMouseToViewportBehavior(EMouseLockMode::DoNotLock);
		SetInputMode(InputMode);

		bShowMouseCursor = true;
	}
}

void AForgePlayerController::HideTitleScreen()
{
	if (TitleScreen)
	{
		TitleScreen->RemoveFromParent();
		TitleScreen = nullptr;
	}

	SetInputMode(FInputModeGameOnly());
	bShowMouseCursor = false;
}