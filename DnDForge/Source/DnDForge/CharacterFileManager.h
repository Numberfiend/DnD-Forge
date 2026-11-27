// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "CharacterData.h"

class DNDFORGE_API CharacterFileManager
{
public:
	static bool SaveCharacter(
		const ForgeCharacterData& CharacterData,
		FString& OutError);
	static bool LoadCharacter(
		const FString& CharacterName,
		ForgeCharacterData& OutCharacterData,
		FString& OutError
	);
	static bool DeleteCharacter(
		const FString& CharacterName,
		FString& OutError
	);

	static TArray<FString> GetSavedCharacters();
};
