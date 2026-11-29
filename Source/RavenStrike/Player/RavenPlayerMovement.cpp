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

    if (Character)
    {
        Character->GetCharacterMovement()->MaxWalkSpeed =
            bEnabled ? SprintSpeed : WalkSpeed;
    }
}

void URavenPlayerMovement::SetCrouching(bool bEnabled)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (Character)
    {
        Character->GetCharacterMovement()->MaxWalkSpeed =
            bEnabled ? CrouchSpeed : WalkSpeed;

        Character->Crouch(bEnabled);
    }
}
