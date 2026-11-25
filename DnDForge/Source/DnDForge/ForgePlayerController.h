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

	UFUNCTION(BlueprintCallable, Category = "UI")
	void HideTitleScreen();

protected:
	virtual void BeginPlay() override;

private:
	UPROPERTY()
	TObjectPtr<UUserWidget> TitleScreen;
};