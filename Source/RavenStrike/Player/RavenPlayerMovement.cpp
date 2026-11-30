#include "RavenPlayerMovement.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

URavenPlayerMovement::URavenPlayerMovement()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerMovement::SetSprinting(bool bEnabled)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character)
    {
        return;
    }

    if (Character->bIsCrouched)
    {
        bWantsToSprint = false;
        return;
    }

    bWantsToSprint = bEnabled;

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement)
    {
        return;
    }

    Movement->MaxWalkSpeed =
        bWantsToSprint ? SprintSpeed : WalkSpeed;
}

void URavenPlayerMovement::SetCrouching(bool bEnabled)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character)
    {
        return;
    }

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement)
    {
        return;
    }

    if (bEnabled)
    {
        bWantsToSprint = false;

        Character->Crouch();

        Movement->MaxWalkSpeed = CrouchSpeed;
    }
    else
    {
        Character->UnCrouch();

        Movement->MaxWalkSpeed =
            bWantsToSprint ? SprintSpeed : WalkSpeed;
    }
}
