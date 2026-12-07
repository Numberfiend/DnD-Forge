// Fill out your copyright notice in the Description page of Project Settings.


#include "ForgeCharacterEntryWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UForgeCharacterEntryWidget::NativeConstruct()
{
    Super::NativeConstruct();

    if (BTN_SelectCharacter)
    {
        BTN_SelectCharacter->OnClicked.AddDynamic(
            this,
            &UForgeCharacterEntryWidget::HandleSelection
        );
    }
}

void UForgeCharacterEntryWidget::SetCharacterName(const FString& NewName)
{
    CharacterName = NewName;

    if (TXT_CharacterName)
    {
        TXT_CharacterName->SetText(FText::FromString(CharacterName));
    }
}

void UForgeCharacterEntryWidget::HandleSelection()
{
    
    UE_LOG(
        LogTemp,
        Log,
        TEXT("Selected character: %s"),
        *CharacterName
    );
}
