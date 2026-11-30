
#include "RavenPlayerMovement.h"

#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"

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

    if (bIsSliding)
    {
        bWantsToSprint = bEnabled;
        return;
    }

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement)
    {
        return;
    }

    if (Character->bIsCrouched || Movement->IsFalling())
    {
        bWantsToSprint = false;
        return;
    }

    bWantsToSprint = bEnabled;

    Movement->MaxWalkSpeed =
        bWantsToSprint ? SprintSpeed : WalkSpeed;
}

void URavenPlayerMovement::SetCrouching(bool bEnabled)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character || bIsSliding)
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

        Movement->MaxWalkSpeed = WalkSpeed;
    }
}

void URavenPlayerMovement::StartSliding()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character || bIsSliding || !GetWorld())
    {
        return;
    }

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement ||
        Movement->IsFalling() ||
        !Movement->IsMovingOnGround() ||
        !bWantsToSprint ||
        Character->bIsCrouched)
    {
        return;
    }

    const FVector HorizontalVelocity(
        Movement->Velocity.X,
        Movement->Velocity.Y,
        0.0f
    );

    if (HorizontalVelocity.Size() < SprintSpeed * 0.5f)
    {
        return;
    }

    PreviousMovementSpeed = Movement->MaxWalkSpeed;

    PreviousGroundFriction = Movement->GroundFriction;

    PreviousBrakingDeceleration =
        Movement->BrakingDecelerationWalking;

    bIsSliding = true;

    Character->Crouch();

    Movement->GroundFriction = 0.5f;
    Movement->BrakingDecelerationWalking = 200.0f;

    Movement->Velocity =
        HorizontalVelocity.GetSafeNormal() * SlideSpeed;

    Movement->MaxWalkSpeed = SlideSpeed;

    GetWorld()->GetTimerManager().SetTimer(
        SlideTimerHandle,
        this,
        &URavenPlayerMovement::FinishSliding,
        FMath::Max(0.1f, SlideDuration),
        false
    );
}

void URavenPlayerMovement::StopSliding()
{
    if (!bIsSliding)
    {
        return;
    }

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            SlideTimerHandle
        );
    }

    FinishSliding();
}

void URavenPlayerMovement::FinishSliding()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character)
    {
        bIsSliding = false;
        return;
    }

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    bIsSliding = false;

    if (!Movement)
    {
        return;
    }

    Movement->GroundFriction = PreviousGroundFriction;

    Movement->BrakingDecelerationWalking =
        PreviousBrakingDeceleration;

    Character->UnCrouch();

    Movement->MaxWalkSpeed =
        bWantsToSprint ? PreviousMovementSpeed : WalkSpeed;
}
