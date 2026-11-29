#include "RavenPlayerController.h"
#include "RavenPlayerCharacter.h"
#include "RavenPlayerMovement.h"
#include "GameFramework/Pawn.h"
#include "Components/InputComponent.h"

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

    if (InputComponent)
    {
        InputComponent->BindAction(
            "ToggleCamera",
            IE_Pressed,
            this,
            &ARavenPlayerController::ToggleCameraView
        );
    }
}

void ARavenPlayerController::UpdateMovementInput(
    float ForwardValue,
    float RightValue
)
{
    APawn* ControlledPawn = GetPawn();

    if (!IsValid(ControlledPawn))
    {
        return;
    }

    ControlledPawn->AddMovementInput(
        ControlledPawn->GetActorForwardVector(),
        ForwardValue
    );

    ControlledPawn->AddMovementInput(
        ControlledPawn->GetActorRightVector(),
        RightValue
    );

    ARavenPlayerCharacter* PlayerCharacter =
        Cast<ARavenPlayerCharacter>(ControlledPawn);

    if (!IsValid(PlayerCharacter) ||
        !IsValid(PlayerCharacter->PlayerMovement))
    {
        return;
    }

    const bool bAutoSprint =
        ForwardValue >= AutoSprintThreshold;

    PlayerCharacter->PlayerMovement->SetSprinting(bAutoSprint);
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
