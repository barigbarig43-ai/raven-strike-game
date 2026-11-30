
#include "RavenCameraSetup.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"

URavenCameraSetup::URavenCameraSetup()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenCameraSetup::SetupCameras()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !Character->GetRootComponent())
    {
        return;
    }

    if (IsValid(FirstPersonCamera) &&
        IsValid(ThirdPersonCamera) &&
        IsValid(CameraBoom))
    {
        ActivateCurrentCamera();
        return;
    }

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement)
    {
        return;
    }

    Character->bUseControllerRotationPitch = false;
    Character->bUseControllerRotationRoll = false;
    Character->bUseControllerRotationYaw = false;

    Movement->bOrientRotationToMovement = true;

    CameraBoom = NewObject<USpringArmComponent>(
        Character,
        TEXT("RavenCameraBoom")
    );

    if (!IsValid(CameraBoom))
    {
        return;
    }

    CameraBoom->SetupAttachment(Character->GetRootComponent());

    CameraBoom->TargetArmLength =
        FMath::Max(0.0f, ThirdPersonArmLength);

    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bDoCollisionTest = true;
    CameraBoom->bEnableCameraLag = true;
    CameraBoom->CameraLagSpeed = 10.0f;

    CameraBoom->RegisterComponent();

    ThirdPersonCamera = NewObject<UCameraComponent>(
        Character,
        TEXT("RavenThirdPersonCamera")
    );

    if (!IsValid(ThirdPersonCamera))
    {
        CameraBoom->DestroyComponent();
        CameraBoom = nullptr;
        return;
    }

    ThirdPersonCamera->SetupAttachment(CameraBoom);
    ThirdPersonCamera->bUsePawnControlRotation = false;
    ThirdPersonCamera->RegisterComponent();

    FirstPersonCamera = NewObject<UCameraComponent>(
        Character,
        TEXT("RavenFirstPersonCamera")
    );

    if (!IsValid(FirstPersonCamera))
    {
        ThirdPersonCamera->DestroyComponent();
        CameraBoom->DestroyComponent();

        ThirdPersonCamera = nullptr;
        CameraBoom = nullptr;

        return;
    }

    FirstPersonCamera->SetupAttachment(
        Character->GetRootComponent()
    );

    FirstPersonCamera->SetRelativeLocation(FirstPersonOffset);
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->RegisterComponent();

    bIsFirstPerson = false;

    ActivateCurrentCamera();
}

void URavenCameraSetup::ActivateCurrentCamera()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !IsValid(FirstPersonCamera) ||
        !IsValid(ThirdPersonCamera))
    {
        return;
    }

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement)
    {
        return;
    }

    if (bIsFirstPerson)
    {
        Character->bUseControllerRotationYaw = true;
        Character->bUseControllerRotationPitch = true;
        Character->bUseControllerRotationRoll = false;

        Movement->bOrientRotationToMovement = false;
    }
    else
    {
        Character->bUseControllerRotationYaw = false;
        Character->bUseControllerRotationPitch = false;
        Character->bUseControllerRotationRoll = false;

        Movement->bOrientRotationToMovement = true;
    }

    FirstPersonCamera->SetActive(bIsFirstPerson);
    ThirdPersonCamera->SetActive(!bIsFirstPerson);
}

void URavenCameraSetup::SwitchView()
{
    if (!IsValid(FirstPersonCamera) ||
        !IsValid(ThirdPersonCamera))
    {
        return;
    }

    bIsFirstPerson = !bIsFirstPerson;

    ActivateCurrentCamera();
}

bool URavenCameraSetup::IsFirstPerson() const
{
    return bIsFirstPerson;
}
