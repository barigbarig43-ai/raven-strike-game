#include "RavenWeaponReload.h"

URavenWeaponReload::URavenWeaponReload()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenWeaponReload::ReloadWeapon()
{
    if (CurrentAmmo >= MagazineCapacity)
    {
        return;
    }

    CurrentAmmo = MagazineCapacity;

    UE_LOG(LogTemp, Log, TEXT("Weapon reloaded"));
}
