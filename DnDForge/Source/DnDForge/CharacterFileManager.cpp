#include "CharacterFileManager.h"

#include "JsonObjectConverter.h"
#include "Misc/FileHelper.h"
#include "Misc/Paths.h"
#include "HAL/PlatformFileManager.h"

bool CharacterFileManager::SaveCharacter(
    const ForgeCharacterData& CharacterData,
    FString& OutError
)
{
    
    if (CharacterData.CharacterName.TrimStartAndEnd().IsEmpty())
    {
        OutError = TEXT("Character name cannot be empty.");
        return false;
    }

    FString DirectoryPath = FPaths::ProjectSavedDir() / TEXT("Characters");

    IPlatformFile& PlatformFile =
        FPlatformFileManager::Get().GetPlatformFile();

    if (!PlatformFile.CreateDirectoryTree(*DirectoryPath))
    {
        OutError = TEXT("Could not create Characters directory.");
        return false;
    }

    FString FileName = FPaths::MakeValidFileName(
        CharacterData.CharacterName
    );

    FString FilePath = FPaths::Combine(
        DirectoryPath,
        FileName + TEXT(".json")
    );

    FString JsonString;

    if (!FJsonObjectConverter::UStructToJsonObjectString(
        CharacterData,
        JsonString
    ))
    {
        OutError = TEXT("Failed to convert character data to JSON.");
        return false;
    }

    if (!FFileHelper::SaveStringToFile(JsonString, *FilePath))
    {
        OutError = TEXT("Failed to save character file.");
        return false;
    }

    OutError.Empty();

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Character saved successfully: %s"),
        *FilePath
    );

    return true;
}
bool CharacterFileManager::LoadCharacter(
    const FString& CharacterName,
    ForgeCharacterData& OutCharacterData,
    FString& OutError
)
{
    FString FileName = FPaths::MakeValidFileName(CharacterName);

    FString FilePath = FPaths::Combine(
        FPaths::ProjectSavedDir(),
        TEXT("Characters"),
        FileName + TEXT(".json")
    );

    FString JsonString;

    if (!FFileHelper::LoadFileToString(JsonString, *FilePath))
    {
        OutError = TEXT("Could not find or read character file.");
        return false;
    }

    if (!FJsonObjectConverter::JsonObjectStringToUStruct(
        JsonString,
        &OutCharacterData,
        0,
        0
    ))
    {
        OutError = TEXT("Failed to convert JSON into character data.");
        return false;
    }

    OutError.Empty();

    return true;
}

TArray<FString> CharacterFileManager::GetSavedCharacters()
{
    TArray<FString> CharacterNames;

    FString DirectoryPath = FPaths::ProjectSavedDir() / TEXT("Characters");

    IPlatformFile& PlatformFile =
        FPlatformFileManager::Get().GetPlatformFile();

    if (!PlatformFile.DirectoryExists(*DirectoryPath))
    {
        return CharacterNames;
    }

    PlatformFile.FindFiles(
        CharacterNames,
        *DirectoryPath,
        TEXT("json")
    );

    for (FString& CharacterName : CharacterNames)
    {
        CharacterName = FPaths::GetBaseFilename(CharacterName);
    }

    return CharacterNames;
}
bool CharacterFileManager::DeleteCharacter(
    const FString& CharacterName,
    FString& OutError
)
{
    FString FileName = FPaths::MakeValidFileName(CharacterName);

    FString FilePath = FPaths::Combine(
        FPaths::ProjectSavedDir(),
        TEXT("Characters"),
        FileName + TEXT(".json")
    );

    IPlatformFile& PlatformFile =
        FPlatformFileManager::Get().GetPlatformFile();

    if (!PlatformFile.FileExists(*FilePath))
    {
        OutError = TEXT("Character file does not exist.");
        return false;
    }

    if (!PlatformFile.DeleteFile(*FilePath))
    {
        OutError = TEXT("Failed to delete character file.");
        return false;
    }

    OutError.Empty();

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("Character deleted: %s"),
        *CharacterName
    );

    return true;
}