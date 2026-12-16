// Fill out your copyright notice in the Description page of Project Settings.


#include "ForgeCharacterEntryWidget.h"
#include "Components/Button.h"
#include "Components/TextBlock.h"

void UForgeCharacterEntryWidget::NativeConstruct()
{
    Super::NativeConstruct();
    SetSelected(false);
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
    
    OnCharacterSelected.Broadcast(CharacterName);
}

void UForgeCharacterEntryWidget::SetSelected(bool bSelected)
{
    if (!BTN_SelectCharacter)
        return;

    FButtonStyle ButtonStyle = BTN_SelectCharacter->GetStyle();

    FSlateColor SelectedSlateColor(
        bSelected ? SelectedColor : NormalColor
    );

    ButtonStyle.SetNormal(FSlateBrush());
    ButtonStyle.Normal.TintColor = SelectedSlateColor;

    ButtonStyle.SetHovered(FSlateBrush());
    ButtonStyle.Hovered.TintColor = SelectedSlateColor;

    ButtonStyle.SetPressed(FSlateBrush());
    ButtonStyle.Pressed.TintColor = SelectedSlateColor;

    BTN_SelectCharacter->SetStyle(ButtonStyle);
}