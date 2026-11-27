#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LevelSequence.h"
#include "Camera/CameraActor.h"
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
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cinematics")
    TObjectPtr<ULevelSequence> HubToWorkshopSequence;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cinematics")
    TObjectPtr<ULevelSequence> WorkshopToHubSequence;
 

protected:

    virtual void BeginPlay() override;

    virtual bool InputKey(
        const FInputKeyEventArgs& Params
    ) override;

private:
    ACameraActor* FindMenuCamera(FName CameraName);

    UPROPERTY()
    TObjectPtr<UUserWidget> CurrentWidget;

    bool bShowingTitleScreen = false;

    void ShowMainHub();

    void SetMenuCamera(FName CameraName);

    UFUNCTION()
    void ShowCharacterWorkshop();
    UFUNCTION()
    void ExitGame();

    void PlayHubToWorkshopSequence();
    UFUNCTION()
    void OnHubToWorkshopSequenceFinished();

    void PlayWorkshopToHubSequence();

    UFUNCTION()
    void ReturnToMainHub();

    UFUNCTION()
    void OnWorkshopToHubSequenceFinished();

    void SetCurrentWidget(TSubclassOf<UUserWidget> WidgetClass);
};