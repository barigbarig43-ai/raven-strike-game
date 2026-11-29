#include "RavenCameraSetup.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Character.h"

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

    FirstPersonCamera->SetActive(false);
    ThirdPersonCamera->SetActive(true);

    bIsFirstPerson = false;
}

void URavenCameraSetup::SwitchView()
{
    if (!IsValid(FirstPersonCamera) ||
        !IsValid(ThirdPersonCamera))
    {
        return;
    }

    bIsFirstPerson = !bIsFirstPerson;

    FirstPersonCamera->SetActive(bIsFirstPerson);
    ThirdPersonCamera->SetActive(!bIsFirstPerson);
}

bool URavenCameraSetup::IsFirstPerson() const
{
    return bIsFirstPerson;
}
