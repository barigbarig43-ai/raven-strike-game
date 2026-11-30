#include "RavenWeaponReload.h"

#include "Engine/World.h"
#include "TimerManager.h"

URavenWeaponReload::URavenWeaponReload()
{
    PrimaryComponentTick.bCanEverTick = false;
}

bool URavenWeaponReload::CanReload() const
{
    return !bIsReloading &&
           CurrentAmmo < MagazineCapacity &&
           ReserveAmmo > 0;
}

void URavenWeaponReload::ReloadWeapon()
{
    if (!CanReload() || !GetWorld())
    {
        return;
    }

    bIsReloading = true;

    const float SafeReloadDuration =
        FMath::Max(0.1f, ReloadDuration);

    FTimerHandle ReloadTimerHandle;

    GetWorld()->GetTimerManager().SetTimer(
        ReloadTimerHandle,
        [this]()
        {
            if (!IsValid(this))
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
                TEXT("Weapon reloaded: %d / %d | Reserve: %d"),
                CurrentAmmo,
                MagazineCapacity,
                ReserveAmmo
            );
        },
        SafeReloadDuration,
        false
    );
}
