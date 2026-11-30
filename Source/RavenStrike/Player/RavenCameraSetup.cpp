
#include "RavenCameraSetup.h"

#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "GameFramework/Character.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "GameFramework/Controller.h"

URavenCameraSetup::URavenCameraSetup()
{
    PrimaryComponentTick.bCanEverTick = true;
}

void URavenCameraSetup::BeginPlay()
{
    Super::BeginPlay();

    SetupCameras();
}

void URavenCameraSetup::SetupCameras()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !Character->GetRootComponent() ||
        !Character->GetCharacterMovement())
    {
        return;
    }

    CharacterMesh = Character->GetMesh();

    // Create the camera boom only if it does not exist.
    if (!IsValid(CameraBoom))
    {
        CameraBoom = NewObject<USpringArmComponent>(
            Character,
            TEXT("RavenCameraBoom")
        );

        if (!IsValid(CameraBoom))
        {
            return;
        }

        CameraBoom->SetupAttachment(
            Character->GetRootComponent()
        );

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
    }

    // Create the third-person camera if missing.
    if (!IsValid(ThirdPersonCamera))
    {
        ThirdPersonCamera = NewObject<UCameraComponent>(
            Character,
            TEXT("RavenThirdPersonCamera")
        );

        if (!IsValid(ThirdPersonCamera))
        {
            return;
        }

        ThirdPersonCamera->SetupAttachment(CameraBoom);
        ThirdPersonCamera->bUsePawnControlRotation = false;
        ThirdPersonCamera->SetAutoActivate(false);

        ThirdPersonCamera->RegisterComponent();
    }

    // Create the first-person camera if missing.
    if (!IsValid(FirstPersonCamera))
    {
        FirstPersonCamera = NewObject<UCameraComponent>(
            Character,
            TEXT("RavenFirstPersonCamera")
        );

        if (!IsValid(FirstPersonCamera))
        {
            return;
        }

        FirstPersonCamera->SetupAttachment(
            Character->GetRootComponent()
        );

        FirstPersonCamera->SetRelativeLocation(
            FirstPersonOffset
        );

        FirstPersonCamera->bUsePawnControlRotation = true;
        FirstPersonCamera->SetAutoActivate(false);

        FirstPersonCamera->RegisterComponent();
    }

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

    if (!Character->IsLocallyControlled())
    {
        FirstPersonCamera->SetActive(false);
        ThirdPersonCamera->SetActive(false);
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
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !Character->IsLocallyControlled() ||
        !IsValid(FirstPersonCamera) ||
        !IsValid(ThirdPersonCamera))
    {
        return;
    }

    bIsFirstPerson = !bIsFirstPerson;

    ActivateCurrentCamera();
}

void URavenCameraSetup::ApplyRecoil()
{
    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !Character->IsLocallyControlled())
    {
        return;
    }

    const float SafeMaxPitch =
        FMath::Max(0.0f, MaxRecoilPitch);

    const float SafeMaxYaw =
        FMath::Max(0.0f, MaxRecoilYaw);

    TargetRecoilPitch = FMath::Clamp(
        TargetRecoilPitch + FMath::Max(0.0f, RecoilPitch),
        0.0f,
        SafeMaxPitch
    );

    TargetRecoilYaw = FMath::Clamp(
        TargetRecoilYaw + FMath::RandRange(
            -FMath::Max(0.0f, RecoilYaw),
            FMath::Max(0.0f, RecoilYaw)
        ),
        -SafeMaxYaw,
        SafeMaxYaw
    );
}

void URavenCameraSetup::TickComponent(
    float DeltaTime,
    ELevelTick TickType,
    FActorComponentTickFunction* ThisTickFunction
)
{
    Super::TickComponent(
        DeltaTime,
        TickType,
        ThisTickFunction
    );

    ACharacter* Character = Cast<ACharacter>(GetOwner());

    if (!IsValid(Character) ||
        !Character->IsLocallyControlled())
    {
        return;
    }

    AController* Controller = Character->GetController();

    if (!IsValid(Controller))
    {
        return;
    }

    const float SafeRecoverySpeed =
        FMath::Max(0.1f, RecoilRecoverySpeed);

    const float RecoveryAlpha =
        FMath::Clamp(
            DeltaTime * SafeRecoverySpeed,
            0.0f,
            1.0f
        );

    const float PitchStep = FMath::FInterpTo(
        CurrentRecoilPitch,
        TargetRecoilPitch,
        DeltaTime,
        SafeRecoverySpeed
    );

    const float YawStep = FMath::FInterpTo(
        CurrentRecoilYaw,
        TargetRecoilYaw,
        DeltaTime,
        SafeRecoverySpeed
    );

    const float PitchDelta =
        PitchStep - CurrentRecoilPitch;

    const float YawDelta =
        YawStep - CurrentRecoilYaw;

    CurrentRecoilPitch = PitchStep;
    CurrentRecoilYaw = YawStep;

    TargetRecoilPitch = FMath::Lerp(
        TargetRecoilPitch,
        0.0f,
        RecoveryAlpha
    );

    TargetRecoilYaw = FMath::Lerp(
        TargetRecoilYaw,
        0.0f,
        RecoveryAlpha
    );

    if (!FMath::IsNearlyZero(PitchDelta) ||
        !FMath::IsNearlyZero(YawDelta))
    {
        Controller->AddPitchInput(PitchDelta);
        Controller->AddYawInput(YawDelta);
    }
}

bool URavenCameraSetup::IsFirstPerson() const
{
    return bIsFirstPerson;
}
