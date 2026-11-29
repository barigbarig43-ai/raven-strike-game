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

public:
    virtual void SetupInputComponent() override;

    UFUNCTION(BlueprintCallable, Category="Movement")
    void UpdateMovementInput(float ForwardValue, float RightValue);

    UFUNCTION(BlueprintCallable, Category="Camera")
    void ToggleCameraView();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float AutoSprintThreshold = 0.95f;
};
