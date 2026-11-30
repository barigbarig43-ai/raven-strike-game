
#include "RavenWeaponBase.h"

#include "Components/StaticMeshComponent.h"
#include "Engine/World.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

ARavenWeaponBase::ARavenWeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;

    bReplicates = true;
    SetReplicateMovement(false);

    WeaponMesh = CreateDefaultSubobject<UStaticMeshComponent>(
        TEXT("WeaponMesh")
    );

    SetRootComponent(WeaponMesh);

    WeaponMesh->SetCollisionEnabled(
        ECollisionEnabled::NoCollision
    );

    WeaponMesh->SetIsReplicated(false);

    CurrentAmmo = MagazineCapacity;
}

void ARavenWeaponBase::BeginPlay()
{
    Super::BeginPlay();

    MagazineCapacity = FMath::Max(1, MagazineCapacity);
    ReserveAmmo = FMath::Max(0, ReserveAmmo);

    ReloadDuration = FMath::IsFinite(ReloadDuration)
        ? FMath::Max(0.1f, ReloadDuration)
        : 2.0f;

    FireRate = FMath::IsFinite(FireRate)
        ? FMath::Max(0.01f, FireRate)
        : 0.1f;

    Damage = FMath::IsFinite(Damage)
        ? FMath::Max(0.0f, Damage)
        : 25.0f;

    CurrentAmmo = FMath::Clamp(
        CurrentAmmo,
        0,
        MagazineCapacity
    );

    bIsReloading = false;
}

void ARavenWeaponBase::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(
            ReloadTimerHandle
        );
    }

    bIsReloading = false;

    Super::EndPlay(EndPlayReason);
}

void ARavenWeaponBase::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ARavenWeaponBase, CurrentAmmo);
    DOREPLIFETIME(ARavenWeaponBase, ReserveAmmo);
    DOREPLIFETIME(ARavenWeaponBase, bIsReloading);
}

bool ARavenWeaponBase::Fire()
{
    if (!HasAuthority())
    {
        return false;
    }

    if (bIsReloading || !HasAmmo())
    {
        return false;
    }

    CurrentAmmo = FMath::Max(0, CurrentAmmo - 1);

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Fired. Ammo: %d / %d"),
        *WeaponName,
        CurrentAmmo,
        ReserveAmmo
    );

    ForceNetUpdate();

    return true;
}

void ARavenWeaponBase::ReloadWeapon()
{
    if (!HasAuthority())
    {
        return;
    }

    if (bIsReloading ||
        CurrentAmmo >= MagazineCapacity ||
        ReserveAmmo <= 0)
    {
        return;
    }

    UWorld* World = GetWorld();

    if (!World)
    {
        return;
    }

    ReloadDuration = FMath::IsFinite(ReloadDuration)
        ? FMath::Max(0.1f, ReloadDuration)
        : 2.0f;

    bIsReloading = true;

    World->GetTimerManager().SetTimer(
        ReloadTimerHandle,
        this,
        &ARavenWeaponBase::FinishReload,
        ReloadDuration,
        false
    );

    if (!World->GetTimerManager().IsTimerActive(
        ReloadTimerHandle
    ))
    {
        bIsReloading = false;
        return;
    }

    ForceNetUpdate();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Reloading..."),
        *WeaponName
    );
}

void ARavenWeaponBase::CancelReload()
{
    if (!HasAuthority())
    {
        return;
    }

    if (!bIsReloading)
    {
        return;
    }

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(
            ReloadTimerHandle
        );
    }

    bIsReloading = false;

    ForceNetUpdate();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Reload Cancelled."),
        *WeaponName
    );
}

void ARavenWeaponBase::RestoreWeaponState(
    int32 SavedCurrentAmmo,
    int32 SavedReserveAmmo
)
{
    if (!HasAuthority())
    {
        return;
    }

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(
            ReloadTimerHandle
        );
    }

    MagazineCapacity = FMath::Max(1, MagazineCapacity);

    CurrentAmmo = FMath::Clamp(
        SavedCurrentAmmo,
        0,
        MagazineCapacity
    );

    ReserveAmmo = FMath::Max(
        0,
        SavedReserveAmmo
    );

    bIsReloading = false;

    ForceNetUpdate();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Weapon State Restored. Ammo: %d / %d"),
        *WeaponName,
        CurrentAmmo,
        ReserveAmmo
    );
}

// حفظ بيانات السلاح الحالية.
void ARavenWeaponBase::CaptureWeaponState(
    FPlayerWeaponSnapshot& OutSnapshot
) const
{
    if (!HasAuthority())
    {
        return;
    }

    OutSnapshot.WeaponClass = GetClass();
    OutSnapshot.WeaponName = WeaponName;
    OutSnapshot.MagazineCapacity = MagazineCapacity;
    OutSnapshot.CurrentAmmo = CurrentAmmo;
    OutSnapshot.ReserveAmmo = ReserveAmmo;
    OutSnapshot.Damage = Damage;
    OutSnapshot.FireRate = FireRate;
    OutSnapshot.ReloadDuration = ReloadDuration;
    OutSnapshot.bIsValid = true;
}

// استعادة بيانات السلاح المحفوظة.
void ARavenWeaponBase::ApplyWeaponSnapshot(
    const FPlayerWeaponSnapshot& Snapshot
)
{
    if (!HasAuthority() || !Snapshot.bIsValid)
    {
        return;
    }

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(
            ReloadTimerHandle
        );
    }

    WeaponName = Snapshot.WeaponName;

    MagazineCapacity = FMath::Max(
        1,
        Snapshot.MagazineCapacity
    );

    Damage = FMath::IsFinite(Snapshot.Damage)
        ? FMath::Max(0.0f, Snapshot.Damage)
        : 25.0f;

    FireRate = FMath::IsFinite(Snapshot.FireRate)
        ? FMath::Max(0.01f, Snapshot.FireRate)
        : 0.1f;

    ReloadDuration = FMath::IsFinite(Snapshot.ReloadDuration)
        ? FMath::Max(0.1f, Snapshot.ReloadDuration)
        : 2.0f;

    RestoreWeaponState(
        Snapshot.CurrentAmmo,
        Snapshot.ReserveAmmo
    );

    bIsReloading = false;

    ForceNetUpdate();
}

void ARavenWeaponBase::FinishReload()
{
    if (!HasAuthority() || !bIsReloading)
    {
        return;
    }

    const int32 SafeMagazineCapacity =
        FMath::Max(1, MagazineCapacity);

    const int32 SafeCurrentAmmo =
        FMath::Clamp(
            CurrentAmmo,
            0,
            SafeMagazineCapacity
        );

    const int32 SafeReserveAmmo =
        FMath::Max(0, ReserveAmmo);

    const int32 AmmoNeeded =
        SafeMagazineCapacity - SafeCurrentAmmo;

    const int32 AmmoToLoad =
        FMath::Min(
            AmmoNeeded,
            SafeReserveAmmo
        );

    CurrentAmmo = SafeCurrentAmmo + AmmoToLoad;
    ReserveAmmo = SafeReserveAmmo - AmmoToLoad;

    bIsReloading = false;

    ForceNetUpdate();

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Reloaded. Magazine: %d / %d"),
        *WeaponName,
        CurrentAmmo,
        ReserveAmmo
    );
}

bool ARavenWeaponBase::HasAmmo() const
{
    return CurrentAmmo > 0 &&
           !bIsReloading;
}
