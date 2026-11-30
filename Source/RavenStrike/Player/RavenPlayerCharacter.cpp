
#include "RavenPlayerCharacter.h"

#include "RavenPlayerHealth.h"
#include "RavenPlayerArmor.h"
#include "RavenPlayerMovement.h"
#include "RavenCameraSetup.h"

#include "Weapons/RavenWeaponFire.h"
#include "Weapons/RavenWeaponBase.h"

#include "Engine/World.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "GameFramework/Controller.h"
#include "Components/InputComponent.h"
#include "Components/SkeletalMeshComponent.h"
#include "Math/RotationMatrix.h"
#include "Net/UnrealNetwork.h"

ARavenPlayerCharacter::ARavenPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = false;

    bReplicates = true;

    PlayerHealth = CreateDefaultSubobject<URavenPlayerHealth>(
        TEXT("PlayerHealth")
    );

    PlayerArmor = CreateDefaultSubobject<URavenPlayerArmor>(
        TEXT("PlayerArmor")
    );

    PlayerMovement = CreateDefaultSubobject<URavenPlayerMovement>(
        TEXT("PlayerMovement")
    );

    PlayerCamera = CreateDefaultSubobject<URavenCameraSetup>(
        TEXT("PlayerCamera")
    );

    WeaponFire = CreateDefaultSubobject<URavenWeaponFire>(
        TEXT("WeaponFire")
    );

    UCharacterMovementComponent* Movement = GetCharacterMovement();

    if (Movement)
    {
        Movement->MaxWalkSpeed = WalkSpeed;
        Movement->MaxWalkSpeedCrouched = CrouchSpeed;
        Movement->JumpZVelocity = JumpHeight;
        Movement->GravityScale = GravityScale;
        Movement->MaxFallSpeed = FallSpeed;
    }
}

void ARavenPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    UCharacterMovementComponent* Movement = GetCharacterMovement();

    if (Movement)
    {
        Movement->MaxWalkSpeed = WalkSpeed;
        Movement->MaxWalkSpeedCrouched = CrouchSpeed;
        Movement->JumpZVelocity = JumpHeight;
        Movement->GravityScale = GravityScale;
        Movement->MaxFallSpeed = FallSpeed;
    }

    if (PlayerMovement)
    {
        PlayerMovement->WalkSpeed = WalkSpeed;
        PlayerMovement->SprintSpeed = SprintSpeed;
        PlayerMovement->CrouchSpeed = CrouchSpeed;
    }

    if (PlayerCamera)
    {
        PlayerCamera->SetupCameras();
    }

    if (HasAuthority() && WeaponFire && GetWorld())
    {
        FActorSpawnParameters SpawnParams;

        SpawnParams.Owner = this;
        SpawnParams.Instigator = this;

        SpawnParams.SpawnCollisionHandlingOverride =
            ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

        ARavenWeaponBase* SpawnedWeapon =
            GetWorld()->SpawnActor<ARavenWeaponBase>(
                ARavenWeaponBase::StaticClass(),
                GetActorLocation(),
                GetActorRotation(),
                SpawnParams
            );

        if (IsValid(SpawnedWeapon))
        {
            EquipWeapon(SpawnedWeapon);
        }
    }
}

void ARavenPlayerCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();

    if (PlayerCamera)
    {
        PlayerCamera->SetupCameras();
        PlayerCamera->ActivateCurrentCamera();
    }
}

void ARavenPlayerCharacter::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    StopWeaponFiring();

    if (WeaponFire)
    {
        WeaponFire->Weapon = nullptr;
    }

    if (HasAuthority() && IsValid(CurrentWeapon))
    {
        CurrentWeapon->Destroy();
    }

    CurrentWeapon = nullptr;

    Super::EndPlay(EndPlayReason);
}

void ARavenPlayerCharacter::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(
        ARavenPlayerCharacter,
        CurrentWeapon
    );
}

void ARavenPlayerCharacter::EquipWeapon(
    ARavenWeaponBase* NewWeapon
)
{
    if (!HasAuthority() || !IsValid(NewWeapon))
    {
        return;
    }

    CurrentWeapon = NewWeapon;

    NewWeapon->SetOwner(this);
    NewWeapon->SetInstigator(this);

    if (GetMesh() &&
        WeaponAttachSocket != NAME_None &&
        GetMesh()->DoesSocketExist(WeaponAttachSocket))
    {
        NewWeapon->AttachToComponent(
            GetMesh(),
            FAttachmentTransformRules::SnapToTargetNotIncludingScale,
            WeaponAttachSocket
        );
    }
    else
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("RAVEN STRIKE: Weapon attachment socket is not configured or does not exist.")
        );
    }

    if (WeaponFire)
    {
        WeaponFire->Weapon = NewWeapon;
    }

    ForceNetUpdate();
}

void ARavenPlayerCharacter::OnRep_CurrentWeapon()
{
    if (WeaponFire)
    {
        WeaponFire->Weapon = CurrentWeapon;
    }
}

void ARavenPlayerCharacter::SetSprintRequested(bool bEnabled)
{
    if (bSprintRequested == bEnabled)
    {
        return;
    }

    bSprintRequested = bEnabled;

    if (PlayerMovement)
    {
        PlayerMovement->SetSprinting(bEnabled);
    }

    if (!HasAuthority())
    {
        ServerSetSprinting(bEnabled);
    }
}

void ARavenPlayerCharacter::ServerSetSprinting_Implementation(
    bool bEnabled
)
{
    bSprintRequested = bEnabled;

    if (!PlayerMovement)
    {
        return;
    }

    if (bEnabled)
    {
        UCharacterMovementComponent* Movement =
            GetCharacterMovement();

        if (!Movement ||
            Movement->IsFalling() ||
            bIsCrouched)
        {
            bSprintRequested = false;
            PlayerMovement->SetSprinting(false);
            return;
        }
    }

    PlayerMovement->SetSprinting(bEnabled);
}

void ARavenPlayerCharacter::ServerStartSliding_Implementation()
{
    if (!HasAuthority() ||
        !PlayerMovement ||
        !GetCharacterMovement())
    {
        return;
    }

    UCharacterMovementComponent* Movement =
        GetCharacterMovement();

    if (Movement->IsFalling() ||
        !Movement->IsMovingOnGround() ||
        bIsCrouched)
    {
        return;
    }

    PlayerMovement->StartSliding();
}

void ARavenPlayerCharacter::ServerStopSliding_Implementation()
{
    if (!HasAuthority() || !PlayerMovement)
    {
        return;
    }

    PlayerMovement->StopSliding();
}

void ARavenPlayerCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent
)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);

    if (!PlayerInputComponent)
    {
        return;
    }

    PlayerInputComponent->BindAxis(
        "MoveForward",
        this,
        &ARavenPlayerCharacter::MoveForward
    );

    PlayerInputComponent->BindAxis(
        "MoveRight",
        this,
        &ARavenPlayerCharacter::MoveRight
    );

    PlayerInputComponent->BindAction(
        "Jump",
        IE_Pressed,
        this,
        &ACharacter::Jump
    );

    PlayerInputComponent->BindAction(
        "Jump",
        IE_Released,
        this,
        &ACharacter::StopJumping
    );

    PlayerInputComponent->BindAction(
        "Crouch",
        IE_Pressed,
        this,
        &ARavenPlayerCharacter::StartCrouching
    );

    PlayerInputComponent->BindAction(
        "Crouch",
        IE_Released,
        this,
        &ARavenPlayerCharacter::StopCrouching
    );

    PlayerInputComponent->BindAction(
        "Slide",
        IE_Pressed,
        this,
        &ARavenPlayerCharacter::StartSliding
    );

    PlayerInputComponent->BindAction(
        "Slide",
        IE_Released,
        this,
        &ARavenPlayerCharacter::StopSliding
    );

    PlayerInputComponent->BindAction(
        "Fire",
        IE_Pressed,
        this,
        &ARavenPlayerCharacter::StartWeaponFiring
    );

    PlayerInputComponent->BindAction(
        "Fire",
        IE_Released,
        this,
        &ARavenPlayerCharacter::StopWeaponFiring
    );

    PlayerInputComponent->BindAction(
        "Reload",
        IE_Pressed,
        this,
        &ARavenPlayerCharacter::ReloadWeapon
    );

    PlayerInputComponent->BindAction(
        "ToggleCamera",
        IE_Pressed,
        this,
        &ARavenPlayerCharacter::ToggleCameraView
    );
}

void ARavenPlayerCharacter::MoveForward(float Value)
{
    if (!Controller)
    {
        return;
    }

    const UCharacterMovementComponent* Movement =
        GetCharacterMovement();

    const bool bShouldSprint =
        Value >= 0.95f &&
        Movement &&
        !Movement->IsFalling() &&
        !bIsCrouched;

    SetSprintRequested(bShouldSprint);

    if (FMath::IsNearlyZero(Value))
    {
        return;
    }

    FRotator ControlRotation = Controller->GetControlRotation();

    ControlRotation.Pitch = 0.0f;
    ControlRotation.Roll = 0.0f;

    const FVector Direction =
        FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::X);

    AddMovementInput(Direction, Value);
}

void ARavenPlayerCharacter::MoveRight(float Value)
{
    if (!Controller || FMath::IsNearlyZero(Value))
    {
        return;
    }

    FRotator ControlRotation = Controller->GetControlRotation();

    ControlRotation.Pitch = 0.0f;
    ControlRotation.Roll = 0.0f;

    const FVector Direction =
        FRotationMatrix(ControlRotation).GetUnitAxis(EAxis::Y);

    AddMovementInput(Direction, Value);
}

void ARavenPlayerCharacter::StartCrouching()
{
    SetSprintRequested(false);

    if (PlayerMovement)
    {
        PlayerMovement->SetCrouching(true);
    }
}

void ARavenPlayerCharacter::StopCrouching()
{
    if (PlayerMovement)
    {
        PlayerMovement->SetCrouching(false);
    }
}

void ARavenPlayerCharacter::StartSliding()
{
    if (HasAuthority())
    {
        ServerStartSliding_Implementation();
    }
    else
    {
        ServerStartSliding();
    }
}

void ARavenPlayerCharacter::StopSliding()
{
    if (HasAuthority())
    {
        ServerStopSliding_Implementation();
    }
    else
    {
        ServerStopSliding();
    }
}

void ARavenPlayerCharacter::ToggleCameraView()
{
    if (PlayerCamera)
    {
        PlayerCamera->SwitchView();
    }
}

void ARavenPlayerCharacter::StartWeaponFiring()
{
    if (WeaponFire)
    {
        WeaponFire->StartFiring();
    }
}

void ARavenPlayerCharacter::StopWeaponFiring()
{
    if (WeaponFire)
    {
        WeaponFire->StopFiring();
    }
}

void ARavenPlayerCharacter::ReloadWeapon()
{
    if (WeaponFire)
    {
        WeaponFire->ReloadWeapon();
    }
}
