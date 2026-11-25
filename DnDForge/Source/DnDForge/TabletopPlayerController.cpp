#include "TabletopPlayerController.h"
#include "Blueprint/UserWidget.h"

void ATabletopPlayerController::BeginPlay() 
{
	Super::BeginPlay();

	if (TitleScreenClass) 
	{
		UUserWidget* TitleScreen = CreateWidget<UUserWidget>(
			this, TitleScreenClass);

		if (TitleScreen) 
		{
			TitleScreen->AddToViewport();
		}
	}

	bShowMouseCursor = true;
	SetInputMode(FInputModeGameAndUI());
}

