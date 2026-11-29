#include "RavenPlayerController.h"

#include "RavenPlayerCharacter.h"
#include "Components/InputComponent.h"
#include "GameFramework/Pawn.h"

void ARavenPlayerController::BeginPlay()
{
    Super::BeginPlay();

    if (GetPawn())
    {
        SetViewTarget(GetPawn());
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

    InputComponent->BindAction(
        "ToggleCamera",
        IE_Pressed,
        this,
        &ARavenPlayerController::ToggleCameraView
    );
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
