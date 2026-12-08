#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "LevelSequence.h"
#include "CharacterData.h"
#include "Camera/CameraActor.h"
#include "ForgePlayerController.generated.h"

class UUserWidget;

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
    void OnCharacterNameChanged(const FText& NewText);
    UFUNCTION()
    void OnSpeciesChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
    UFUNCTION()
    void OnClassChanged(FString SelectedItem, ESelectInfo::Type SelectionType);
    UFUNCTION()
    void OnBackgroundChanged(const FText& NewText);
    UFUNCTION()
    void OnSubclassChanged(const FText& NewText);
    UFUNCTION()
    void SaveCharacter();
};