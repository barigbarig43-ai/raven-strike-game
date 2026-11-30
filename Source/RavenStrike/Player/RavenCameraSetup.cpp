#include "RavenCameraSetup.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"

URavenCameraSetup::URavenCameraSetup()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenCameraSetup::SetupCameras()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character || !Character->GetRootComponent())
    {
        return;
    }

    if (IsValid(FirstPersonCamera) ||
        IsValid(ThirdPersonCamera) ||
        IsValid(CameraBoom))
    {
        return;
    }

    Character->bUseControllerRotationYaw = false;
    Character->GetCharacterMovement()->bOrientRotationToMovement = true;

    CameraBoom = NewObject<USpringArmComponent>(
        Character,
        TEXT("RavenCameraBoom")
    );

    if (!CameraBoom)
    {
        return;
    }

    CameraBoom->SetupAttachment(Character->GetRootComponent());
    CameraBoom->TargetArmLength = ThirdPersonArmLength;
    CameraBoom->bUsePawnControlRotation = true;
    CameraBoom->bDoCollisionTest = true;
    CameraBoom->RegisterComponent();

    ThirdPersonCamera = NewObject<UCameraComponent>(
        Character,
        TEXT("RavenThirdPersonCamera")
    );

    if (!ThirdPersonCamera)
    {
        return;
    }

    ThirdPersonCamera->SetupAttachment(CameraBoom);
    ThirdPersonCamera->bUsePawnControlRotation = false;
    ThirdPersonCamera->RegisterComponent();

    FirstPersonCamera = NewObject<UCameraComponent>(
        Character,
        TEXT("RavenFirstPersonCamera")
    );

    if (!FirstPersonCamera)
    {
        return;
    }

    FirstPersonCamera->SetupAttachment(Character->GetRootComponent());
    FirstPersonCamera->SetRelativeLocation(FirstPersonOffset);
    FirstPersonCamera->bUsePawnControlRotation = true;
    FirstPersonCamera->RegisterComponent();

    bIsFirstPerson = false;

    ActivateCurrentCamera();
}

void URavenCameraSetup::ActivateCurrentCamera()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!Character ||
        !IsValid(FirstPersonCamera) ||
        !IsValid(ThirdPersonCamera))
    {
        return;
    }

    if (bIsFirstPerson)
    {
        Character->bUseControllerRotationYaw = true;
        Character->GetCharacterMovement()->bOrientRotationToMovement = false;
    }
    else
    {
        Character->bUseControllerRotationYaw = false;
        Character->GetCharacterMovement()->bOrientRotationToMovement = true;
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
