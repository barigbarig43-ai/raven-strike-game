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

    if (!Character || Character->bIsCrouched)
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

    if (bEnabled)
    {
        Character->Crouch();

        Character->GetCharacterMovement()->MaxWalkSpeed =
            CrouchSpeed;
    }
    else
    {
        Character->UnCrouch();

        Character->GetCharacterMovement()->MaxWalkSpeed =
            bWantsToSprint ? SprintSpeed : WalkSpeed;
    }
}
