
#include "RavenPlayerCharacter.h"

#include "RavenPlayerHealth.h"
#include "RavenPlayerArmor.h"
#include "RavenPlayerMovement.h"
#include "RavenCameraSetup.h"
#include "RavenGameMode.h"

#include "Weapons/RavenWeaponFire.h"
#include "Weapons/RavenWeaponBase.h"
#include "Weapons/RavenWeaponSnapshot.h"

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

    UCharacterMovementComponent* Movement =
        GetCharacterMovement();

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

    if (HasAuthority() && PlayerHealth)
    {
        PlayerHealth->OnPlayerDied.AddDynamic(
            this,
            &ARavenPlayerCharacter::HandlePlayerDied
        );
    }

    // GameMode مسؤول عن إنشاء السلاح المناسب.

    if (bIsEliminated)
    {
        ApplyEliminationState();
    }
}

void ARavenPlayerCharacter::InitializeDefaultWeapon()
{
    if (!HasAuthority() ||
        bIsEliminated ||
        !WeaponFire ||
        !GetWorld() ||
        IsValid(CurrentWeapon))
    {
        return;
    }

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

void ARavenPlayerCharacter::SetSkipDefaultWeaponSpawn(bool bSkip)
{
    bSkipDefaultWeaponSpawn = bSkip;
}

void ARavenPlayerCharacter::StopWeaponSystemsOnServer()
{
    if (!HasAuthority())
    {
        return;
    }

    if (WeaponFire)
    {
        WeaponFire->StopFiringOnServer();
    }

    if (IsValid(CurrentWeapon))
    {
        CurrentWeapon->CancelReload();
    }

    ForceNetUpdate();
}

bool ARavenPlayerCharacter::RestorePlayerState(
    int32 SavedTeamId,
    float SavedHealth,
    float SavedArmor,
    const FPlayerWeaponSnapshot& SavedWeapon,
    const FVector& SavedLocation,
    const FRotator& SavedRotation,
    const FRotator& SavedControlRotation
)
{
    if (!HasAuthority() ||
        bIsEliminated ||
        SavedTeamId <= 0 ||
        SavedHealth <= 0.0f ||
        !FMath::IsFinite(SavedHealth) ||
        !FMath::IsFinite(SavedArmor) ||
        !FMath::IsFinite(SavedLocation.X) ||
        !FMath::IsFinite(SavedLocation.Y) ||
        !FMath::IsFinite(SavedLocation.Z) ||
        !FMath::IsFinite(SavedRotation.Pitch) ||
        !FMath::IsFinite(SavedRotation.Yaw) ||
        !FMath::IsFinite(SavedRotation.Roll) ||
        !FMath::IsFinite(SavedControlRotation.Pitch) ||
        !FMath::IsFinite(SavedControlRotation.Yaw) ||
        !FMath::IsFinite(SavedControlRotation.Roll) ||
        !SavedWeapon.bIsValid ||
        !SavedWeapon.WeaponClass)
    {
        return false;
    }

    if (!PlayerHealth ||
        !PlayerArmor ||
        !WeaponFire ||
        !GetWorld())
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("RAVEN STRIKE: Restore failed. Required components are missing.")
        );

        return false;
    }

    StopWeaponSystemsOnServer();

    FActorSpawnParameters SpawnParams;

    SpawnParams.Owner = this;
    SpawnParams.Instigator = this;

    SpawnParams.SpawnCollisionHandlingOverride =
        ESpawnActorCollisionHandlingMethod::AlwaysSpawn;

    ARavenWeaponBase* RestoredWeapon =
        GetWorld()->SpawnActor<ARavenWeaponBase>(
            SavedWeapon.WeaponClass,
            SavedLocation,
            SavedRotation,
            SpawnParams
        );

    if (!IsValid(RestoredWeapon))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("RAVEN STRIKE: Could not spawn saved weapon.")
        );

        return false;
    }

    RestoredWeapon->ApplyWeaponSnapshot(SavedWeapon);

    const bool bLocationRestored = SetActorLocation(
        SavedLocation,
        false,
        nullptr,
        ETeleportType::TeleportPhysics
    );

    if (!bLocationRestored)
    {
        RestoredWeapon->Destroy();

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("RAVEN STRIKE: Could not restore player location.")
        );

        return false;
    }

    SetActorRotation(
        SavedRotation,
        ETeleportType::TeleportPhysics
    );

    if (IsValid(CurrentWeapon) &&
        CurrentWeapon != RestoredWeapon)
    {
        CurrentWeapon->Destroy();
    }

    CurrentWeapon = nullptr;

    EquipWeapon(RestoredWeapon);

    if (CurrentWeapon != RestoredWeapon)
    {
        RestoredWeapon->Destroy();
        return false;
    }

    TeamId = SavedTeamId;

    PlayerHealth->RestoreHealth(SavedHealth);
    PlayerArmor->RestoreArmor(SavedArmor);

    if (Controller)
    {
        Controller->SetControlRotation(SavedControlRotation);
    }

    WeaponFire->Weapon = RestoredWeapon;

    bSprintRequested = false;

    if (PlayerMovement)
    {
        PlayerMovement->SetSprinting(false);
        PlayerMovement->StopSliding();
        PlayerMovement->SetCrouching(false);
    }

    if (UCharacterMovementComponent* Movement =
        GetCharacterMovement())
    {
        Movement->StopMovementImmediately();
        Movement->SetMovementMode(MOVE_Walking);
    }

    ForceNetUpdate();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("RAVEN STRIKE: Player state restored. Team: %d"),
        TeamId
    );

    return true;
}

void ARavenPlayerCharacter::PawnClientRestart()
{
    Super::PawnClientRestart();

    if (PlayerCamera)
    {
        PlayerCamera->SetupCameras();
        PlayerCamera->ActivateCurrentCamera();
    }

    if (bIsEliminated)
    {
        ApplyEliminationState();
    }
}

void ARavenPlayerCharacter::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    if (PlayerHealth)
    {
        PlayerHealth->OnPlayerDied.RemoveDynamic(
            this,
            &ARavenPlayerCharacter::HandlePlayerDied
        );
    }

    if (HasAuthority())
    {
        StopWeaponSystemsOnServer();
    }
    else
    {
        StopWeaponFiring();
    }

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

    DOREPLIFETIME(ARavenPlayerCharacter, CurrentWeapon);
    DOREPLIFETIME(ARavenPlayerCharacter, bIsEliminated);
    DOREPLIFETIME(ARavenPlayerCharacter, TeamId);
}

void ARavenPlayerCharacter::EquipWeapon(
    ARavenWeaponBase* NewWeapon
)
{
    if (!HasAuthority() ||
        bIsEliminated ||
        !IsValid(NewWeapon))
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

void ARavenPlayerCharacter::HandlePlayerDied()
{
    if (!HasAuthority() || bIsEliminated)
    {
        return;
    }

    bIsEliminated = true;

    ApplyEliminationState();

    if (UWorld* World = GetWorld())
    {
        if (ARavenGameMode* GameMode =
            World->GetAuthGameMode<ARavenGameMode>())
        {
            GameMode->NotifyPlayerEliminated(this);
        }
    }

    ForceNetUpdate();

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("RAVEN STRIKE: Player eliminated. Team ID: %d"),
        TeamId
    );
}

void ARavenPlayerCharacter::OnRep_IsEliminated()
{
    ApplyEliminationState();
}

void ARavenPlayerCharacter::ApplyEliminationState()
{
    if (!bIsEliminated)
    {
        return;
    }

    bSprintRequested = false;

    if (HasAuthority())
    {
        StopWeaponSystemsOnServer();
    }
    else if (WeaponFire)
    {
        WeaponFire->StopFiring();
    }

    if (HasAuthority() && PlayerMovement)
    {
        PlayerMovement->StopSliding();
    }

    if (PlayerMovement)
    {
        PlayerMovement->SetSprinting(false);
    }

    UCharacterMovementComponent* Movement =
        GetCharacterMovement();

    if (Movement)
    {
        Movement->StopMovementImmediately();
        Movement->DisableMovement();
    }
}

void ARavenPlayerCharacter::SetSprintRequested(bool bEnabled)
{
    if (bIsEliminated)
    {
        return;
    }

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
    if (bIsEliminated)
    {
        return;
    }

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
        bIsEliminated ||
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
        &ARavenPlayerCharacter::HandleJumpPressed
    );

    PlayerInputComponent->BindAction(
        "Jump",
        IE_Released,
        this,
        &ARavenPlayerCharacter::HandleJumpReleased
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

void ARavenPlayerCharacter::HandleJumpPressed()
{
    if (bIsEliminated)
    {
        return;
    }

    Jump();
}

void ARavenPlayerCharacter::HandleJumpReleased()
{
    if (bIsEliminated)
    {
        return;
    }

    StopJumping();
}

void ARavenPlayerCharacter::MoveForward(float Value)
{
    if (bIsEliminated || !Controller)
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
    if (bIsEliminated ||
        !Controller ||
        FMath::IsNearlyZero(Value))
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
    if (bIsEliminated)
    {
        return;
    }

    SetSprintRequested(false);

    if (PlayerMovement)
    {
        PlayerMovement->SetCrouching(true);
    }
}

void ARavenPlayerCharacter::StopCrouching()
{
    if (bIsEliminated)
    {
        return;
    }

    if (PlayerMovement)
    {
        PlayerMovement->SetCrouching(false);
    }
}

void ARavenPlayerCharacter::StartSliding()
{
    if (bIsEliminated)
    {
        return;
    }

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
    if (bIsEliminated)
    {
        return;
    }

    if (PlayerCamera)
    {
        PlayerCamera->SwitchView();
    }
}

void ARavenPlayerCharacter::StartWeaponFiring()
{
    if (bIsEliminated)
    {
        return;
    }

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
    if (bIsEliminated)
    {
        return;
    }

    if (WeaponFire)
    {
        WeaponFire->ReloadWeapon();
    }
}
