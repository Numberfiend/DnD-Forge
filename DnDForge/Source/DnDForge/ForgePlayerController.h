#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"

#include "ForgePlayerController.generated.h"

class UUserWidget;

UCLASS()
class DNDFORGE_API AForgePlayerController : public APlayerController
{
	GENERATED_BODY()

public:

    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> TitleScreenClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> MainHubClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> CharacterWorkshopClass;

protected:

    virtual void BeginPlay() override;

    virtual bool InputKey(
        const FInputKeyEventArgs& Params
    ) override;

private:

    UPROPERTY()
    TObjectPtr<UUserWidget> CurrentWidget;

    bool bShowingTitleScreen = false;

    void ShowMainHub();

    UFUNCTION()
    void ShowCharacterWorkshop();
    UFUNCTION()
    void ExitGame();

    void SetCurrentWidget(TSubclassOf<UUserWidget> WidgetClass);
};