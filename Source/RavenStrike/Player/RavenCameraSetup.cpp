
#include "RavenCameraSetup.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"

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

    CharacterMesh = Character->GetMesh();

    UCharacterMovementComponent* Movement =
        Character->GetCharacterMovement();

    if (!Movement)
    {
        return;
    }

    CameraBoom = NewObject<USpringArmComponent>(
        Character,
        TEXT("RavenCameraBoom")
    );

    if (!IsValid(CameraBoom))
    {
        return;
    }

    CameraBoom->SetupAttachment(Character->GetRootComponent());

    CameraBoom->SetRelativeLocation(
        FVector(0.0f, 0.0f, 60.0f)
    );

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
        Character->bUseControllerRotationPitch = false;
        Character->bUseControllerRotationRoll = false;

        Movement->bOrientRotationToMovement = false;

        if (IsValid(CharacterMesh))
        {
            CharacterMesh->SetOwnerNoSee(true);
        }
    }
    else
    {
        Character->bUseControllerRotationYaw = false;
        Character->bUseControllerRotationPitch = false;
        Character->bUseControllerRotationRoll = false;

        Movement->bOrientRotationToMovement = true;

        if (IsValid(CharacterMesh))
        {
            CharacterMesh->SetOwnerNoSee(false);
        }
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
