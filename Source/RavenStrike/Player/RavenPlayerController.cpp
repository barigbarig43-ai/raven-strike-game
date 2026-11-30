
#include "RavenPlayerController.h"

#include "RavenPlayerCharacter.h"
#include "GameFramework/Pawn.h"
#include "Components/InputComponent.h"

void ARavenPlayerController::BeginPlay()
{
    Super::BeginPlay();

    APawn* ControlledPawn = GetPawn();

    if (IsValid(ControlledPawn))
    {
        SetViewTarget(ControlledPawn);
    }
}

void ARavenPlayerController::OnPossess(APawn* InPawn)
{
    Super::OnPossess(InPawn);

    if (IsValid(InPawn))
    {
        SetViewTarget(InPawn);
    }
}

void ARavenPlayerController::SetupInputComponent()
{
    Super::SetupInputComponent();

    if (!InputComponent)
    {
        return;
    }

    InputComponent->BindAxis(
        "Turn",
        this,
        &ARavenPlayerController::TurnCamera
    );

    InputComponent->BindAxis(
        "LookUp",
        this,
        &ARavenPlayerController::LookUpCamera
    );
}

void ARavenPlayerController::TurnCamera(float Value)
{
    if (!FMath::IsNearlyZero(Value))
    {
        AddYawInput(Value);
    }
}

void ARavenPlayerController::LookUpCamera(float Value)
{
    if (!FMath::IsNearlyZero(Value))
    {
        AddPitchInput(Value);
    }
}

void ARavenPlayerController::ToggleCameraView()
{
    ARavenPlayerCharacter* PlayerCharacter =
        Cast<ARavenPlayerCharacter>(GetPawn());

    if (!IsValid(PlayerCharacter))
    {
        return;
    }

    PlayerCharacter->ToggleCameraView();
}
