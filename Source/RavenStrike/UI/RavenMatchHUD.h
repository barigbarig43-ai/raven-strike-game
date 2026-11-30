
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/HUD.h"
#include "RavenMatchHUD.generated.h"

UCLASS()
class RAVENSTRIKE_API ARavenMatchHUD : public AHUD
{
    GENERATED_BODY()

public:
    ARavenMatchHUD();

protected:
    virtual void BeginPlay() override;

public:
    virtual void DrawHUD() override;

private:
    void DrawMatchInformation();

    void DrawTeamInformation();

    void DrawWinnerInformation();
};
