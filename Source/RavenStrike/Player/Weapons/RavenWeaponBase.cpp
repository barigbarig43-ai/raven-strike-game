#include "RavenWeaponBase.h"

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

    CurrentAmmo = FMath::Clamp(
        CurrentAmmo,
        0,
        MagazineCapacity
    );
}

bool ARavenWeaponBase::Fire()
{
    if (bIsReloading || !HasAmmo())
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Cannot Fire: Reload Required.")
        );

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
        ReserveAmmo <= 0)
    {
        return;
    }

    bIsReloading = true;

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
