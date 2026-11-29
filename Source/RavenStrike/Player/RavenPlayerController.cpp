#include "RavenPlayerController.h"
#include "GameFramework/Pawn.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

void ARavenPlayerController::UpdateMovementInput(
    float ForwardValue,
    float RightValue
)
{
    APawn* ControlledPawn = GetPawn();

    if (!ControlledPawn)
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

    ACharacter* Character = Cast<ACharacter>(ControlledPawn);

    if (Character)
    {
        const bool bAutoSprint =
            ForwardValue >= AutoSprintThreshold;

        Character->GetCharacterMovement()->MaxWalkSpeed =
            bAutoSprint ? 650.0f : 300.0f;
    }
}
