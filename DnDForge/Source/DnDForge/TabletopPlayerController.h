#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "TabletopPlayerController.generated.h"

UCLASS()
class DNDFORGE_API ATabletopPlayerController : public APlayerController
{
	GENERATED_BODY()

protected:
	virtual void BeginPlay() override;

public:
	UPROPERTY(EditDefaultsOnly, Category = "UI")
	TSubclassOf<UUserWidget> TitleScreenClass;
};
