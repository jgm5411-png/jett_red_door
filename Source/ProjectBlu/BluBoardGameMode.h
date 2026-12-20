#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "GameFramework/HUD.h"
#include "BluBoardGameMode.generated.h"

UCLASS()
class PROJECTBLU_API ABluBoardHUD : public AHUD
{
    GENERATED_BODY()
public:
    virtual void DrawHUD() override;
};

UCLASS()
class PROJECTBLU_API ABluBoardGameMode : public AGameModeBase
{
    GENERATED_BODY()
public:
    ABluBoardGameMode();
};
