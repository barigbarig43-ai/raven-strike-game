#include "RavenWeaponBase.h"

ARavenWeaponBase::ARavenWeaponBase()
{
    PrimaryActorTick.bCanEverTick = false;
    CurrentAmmo = MagazineCapacity;
}

bool ARavenWeaponBase::Fire()
{
    if (CurrentAmmo <= 0)
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("No Ammo! Reload Required.")
        );

        return false;
    }

    CurrentAmmo--;

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Fired. Ammo: %d"),
        *WeaponName,
        CurrentAmmo
    );

    return true;
}

void ARavenWeaponBase::ReloadWeapon()
{
    if (CurrentAmmo >= MagazineCapacity)
    {
        return;
    }

    CurrentAmmo = MagazineCapacity;

    UE_LOG(
        LogTemp,
        Display,
        TEXT("%s Reloaded."),
        *WeaponName
    );
}
