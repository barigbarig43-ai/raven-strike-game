
#include "RavenPlayerMovement.h"

#include "GameFramework/Actor.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Engine/World.h"

URavenPlayerMovement::URavenPlayerMovement()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerMovement::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            SlideTimerHandle
        );
    }

    bIsSliding = false;

    Super::EndPlay(EndPlayReason);
}

void URavenPlayerMovement::SetSprinting(bool bEnabled)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) || !Character->HasAuthority())
    {
        return;
    }

    bWantsToSprint = bEnabled;

    if (bIsSliding)
    {
        return;
    }

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement ||
        Character->bIsCrouched ||
        Movement->IsFalling())
    {
        bWantsToSprint = false;
        return;
    }

    const float SafeWalkSpeed =
        FMath::Max(0.0f, WalkSpeed);

    const float SafeSprintSpeed =
        FMath::Max(SafeWalkSpeed, SprintSpeed);

    Movement->MaxWalkSpeed =
        bWantsToSprint ? SafeSprintSpeed : SafeWalkSpeed;
}

void URavenPlayerMovement::SetCrouching(bool bEnabled)
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !Character->HasAuthority() ||
        bIsSliding)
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

        if (Character->bIsCrouched)
        {
            Movement->MaxWalkSpeed =
                FMath::Max(0.0f, CrouchSpeed);
        }
    }
    else
    {
        Character->UnCrouch();

        if (Character->bIsCrouched)
        {
            Movement->MaxWalkSpeed =
                FMath::Max(0.0f, CrouchSpeed);

            return;
        }

        Movement->MaxWalkSpeed =
            FMath::Max(0.0f, WalkSpeed);
    }
}

void URavenPlayerMovement::StartSliding()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !Character->HasAuthority() ||
        bIsSliding ||
        !GetWorld())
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

    const float SafeSprintSpeed =
        FMath::Max(0.0f, SprintSpeed);

    if (HorizontalVelocity.Size() < SafeSprintSpeed * 0.5f)
    {
        return;
    }

    const float SafeSlideSpeed =
        FMath::Max(SafeSprintSpeed, SlideSpeed);

    const float SafeSlideDuration =
        FMath::Max(0.1f, SlideDuration);

    Character->Crouch();

    if (!Character->bIsCrouched)
    {
        return;
    }

    PreviousGroundFriction = Movement->GroundFriction;

    PreviousBrakingDeceleration =
        Movement->BrakingDecelerationWalking;

    bIsSliding = true;

    Movement->GroundFriction = 0.5f;

    Movement->BrakingDecelerationWalking = 200.0f;

    Movement->Velocity =
        HorizontalVelocity.GetSafeNormal() * SafeSlideSpeed;

    Movement->MaxWalkSpeed = SafeSlideSpeed;

    GetWorld()->GetTimerManager().SetTimer(
        SlideTimerHandle,
        this,
        &URavenPlayerMovement::FinishSliding,
        SafeSlideDuration,
        false
    );
}

void URavenPlayerMovement::StopSliding()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) || !Character->HasAuthority())
    {
        return;
    }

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

    if (!IsValid(Character))
    {
        bIsSliding = false;
        return;
    }

    if (!Character->HasAuthority())
    {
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

    const float SafeWalkSpeed =
        FMath::Max(0.0f, WalkSpeed);

    const float SafeSprintSpeed =
        FMath::Max(SafeWalkSpeed, SprintSpeed);

    if (Movement->IsFalling())
    {
        bWantsToSprint = false;
        Movement->MaxWalkSpeed = SafeWalkSpeed;
        return;
    }

    if (Character->bIsCrouched)
    {
        bWantsToSprint = false;

        Movement->MaxWalkSpeed =
            FMath::Max(0.0f, CrouchSpeed);

        return;
    }

    Movement->MaxWalkSpeed =
        bWantsToSprint ? SafeSprintSpeed : SafeWalkSpeed;
}
