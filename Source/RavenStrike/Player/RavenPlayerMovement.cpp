#include "RavenPlayerMovement.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

URavenPlayerMovement::URavenPlayerMovement()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerMovement::SetSprinting(bool bEnabled)
{
    bWantsToSprint = bEnabled;

    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character)
    {
        return;
    }

    if (Character->bIsCrouched)
    {
        return;
    }

    Character->GetCharacterMovement()->MaxWalkSpeed =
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
