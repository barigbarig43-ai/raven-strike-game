
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerController.h"
#include "RavenPlayerController.generated.h"

UCLASS()
class RAVENSTRIKE_API ARavenPlayerController : public APlayerController
{
    GENERATED_BODY()

protected:
    virtual void BeginPlay() override;

    virtual void OnPossess(APawn* InPawn) override;

    void TurnCamera(float Value);

    void LookUpCamera(float Value);

public:
    virtual void SetupInputComponent() override;

    UFUNCTION(BlueprintCallable, Category="Camera")
    void ToggleCameraView();
};
