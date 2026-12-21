#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LevelSequence.h"
#include "CharacterData.h"
#include "Components/EditableTextBox.h"
#include "Components/TextBlock.h"
#include "Camera/CameraActor.h"
#include "ForgePlayerController.generated.h"

class UUserWidget;
class UForgeCharacterEntryWidget;

UCLASS()
class DNDFORGE_API AForgePlayerController : public APlayerController
{
	GENERATED_BODY()

public:
    ForgeCharacterData CurrentCharacterData;
    
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> TitleScreenClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> MainHubClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> CharacterWorkshopClass;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> CreateCharacterClass;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> LoadCharacterClass;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "UI")
    TSubclassOf<UUserWidget> CharacterListEntryClass;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cinematics")
    TObjectPtr<ULevelSequence> HubToWorkshopSequence;
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category = "Cinematics")
    TObjectPtr<ULevelSequence> WorkshopToHubSequence;
 
    UFUNCTION()
    void OnCharacterEntrySelected(const FString& CharacterName);

    UPROPERTY()
    TObjectPtr<UForgeCharacterEntryWidget> SelectedCharacterEntry = nullptr;

protected:

    virtual void BeginPlay() override;

    virtual bool InputKey(
        const FInputKeyEventArgs& Params
    ) override;

private:
    ACameraActor* FindMenuCamera(FName CameraName);

    FString SelectedCharacterName;

    UPROPERTY()
    TObjectPtr<UUserWidget> CurrentWidget;

    bool bShowingTitleScreen = false;

    void ShowMainHub();

    void SetMenuCamera(FName CameraName);

    UFUNCTION()
    void ShowCharacterWorkshop();
    UFUNCTION()
    void ShowCreateCharacter();

    UFUNCTION()
    void ShowLoadCharacter();

    UFUNCTION()
    void ReturnToWorkshop(); 
    UFUNCTION()
    void LoadSelectedCharacter();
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

  
    UFUNCTION()
    void SaveCharacter();

};