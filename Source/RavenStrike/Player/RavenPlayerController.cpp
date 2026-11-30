
#include "RavenPlayerController.h"

#include "RavenPlayerCharacter.h"
#include "GameFramework/Pawn.h"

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
