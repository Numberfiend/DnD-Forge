// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "ForgeCharacterEntryWidget.generated.h"


class UButton;
class UTextBlock;

DECLARE_DYNAMIC_MULTICAST_DELEGATE_OneParam(
    FOnCharacterEntrySelected,
    const FString&,
    CharacterName
);

UCLASS()
class DNDFORGE_API UForgeCharacterEntryWidget : public UUserWidget
{
	GENERATED_BODY()
public:

    void SetCharacterName(const FString& NewName);
    
    void SetSelected(bool bSelected);

    FString GetCharacterName() const { return CharacterName; }

    UPROPERTY(BlueprintAssignable, Category = "Character")
    FOnCharacterEntrySelected OnCharacterSelected;

protected:

    virtual void NativeConstruct() override;

    UPROPERTY(meta = (BindWidget))
    UButton* BTN_SelectCharacter;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
    FLinearColor SelectedColor = FLinearColor(0.8f, 0.55f, 0.1f, 1.0f);

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Character")
    FLinearColor NormalColor = FLinearColor(0.12f, 0.12f, 0.12f, 1.0f);

    UPROPERTY(meta = (BindWidget))
    UTextBlock* TXT_CharacterName;

private:

    FString CharacterName;

    UFUNCTION()
    void HandleSelection();
};
