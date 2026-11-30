
#include "RavenWeaponBase.h"

#include "Engine/World.h"
#include "TimerManager.h"

ARavenWeaponBase::ARavenWeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;
    CurrentAmmo = MagazineCapacity;
}

void ARavenWeaponBase::BeginPlay()
{
    Super::BeginPlay();

    MagazineCapacity = FMath::Max(1, MagazineCapacity);
    ReserveAmmo = FMath::Max(0, ReserveAmmo);
    ReloadDuration = FMath::Max(0.1f, ReloadDuration);
    FireRate = FMath::Max(0.01f, FireRate);
    Damage = FMath::Max(0.0f, Damage);

    CurrentAmmo = FMath::Clamp(
        CurrentAmmo,
        0,
        MagazineCapacity
    );
}

void ARavenWeaponBase::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            ReloadTimerHandle
        );
    }

    bIsReloading = false;

    Super::EndPlay(EndPlayReason);
}

bool ARavenWeaponBase::Fire()
{
    if (bIsReloading || !HasAmmo())
    {
        return false;
    }

    CurrentAmmo--;

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Fired. Ammo: %d / %d"),
        *WeaponName,
        CurrentAmmo,
        ReserveAmmo
    );

    return true;
}

void ARavenWeaponBase::ReloadWeapon()
{
    if (bIsReloading ||
        CurrentAmmo >= MagazineCapacity ||
        ReserveAmmo <= 0 ||
        !GetWorld())
    {
        return;
    }

    bIsReloading = true;

    GetWorld()->GetTimerManager().SetTimer(
        ReloadTimerHandle,
        this,
        &ARavenWeaponBase::FinishReload,
        ReloadDuration,
        false
    );

    if (!GetWorld()->GetTimerManager().IsTimerActive(
        ReloadTimerHandle
    ))
    {
        bIsReloading = false;
        return;
    }

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Reloading..."),
        *WeaponName
    );
}

void ARavenWeaponBase::FinishReload()
{
    if (!bIsReloading)
    {
        return;
    }

    const int32 AmmoNeeded =
        MagazineCapacity - CurrentAmmo;

    const int32 AmmoToLoad =
        FMath::Min(AmmoNeeded, ReserveAmmo);

    CurrentAmmo += AmmoToLoad;
    ReserveAmmo -= AmmoToLoad;

    bIsReloading = false;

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
    return CurrentAmmo > 0 && !bIsReloading;
}
