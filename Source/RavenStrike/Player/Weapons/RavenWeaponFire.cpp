
#include "RavenWeaponFire.h"

#include "RavenWeaponBase.h"
#include "Player/RavenPlayerHealth.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"
#include "TimerManager.h"

URavenWeaponFire::URavenWeaponFire()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenWeaponFire::FireWeapon()
{
    PerformFire();
}

void URavenWeaponFire::StartFiring()
{
    if (bIsFiring ||
        !IsValid(Weapon) ||
        Weapon->bIsReloading ||
        !Weapon->HasAmmo())
    {
        return;
    }

    bIsFiring = true;

    PerformFire();

    if (!bIsFiring ||
        !IsValid(Weapon) ||
        Weapon->bIsReloading ||
        !Weapon->HasAmmo())
    {
        StopFiring();
        return;
    }

    const float SafeFireRate =
        FMath::Max(0.01f, Weapon->FireRate);

    UWorld* World = GetWorld();

    if (!World)
    {
        StopFiring();
        return;
    }

    World->GetTimerManager().SetTimer(
        FireTimerHandle,
        this,
        &URavenWeaponFire::PerformFire,
        SafeFireRate,
        true,
        SafeFireRate
    );
}

void URavenWeaponFire::StopFiring()
{
    bIsFiring = false;

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(
            FireTimerHandle
        );
    }
}

void URavenWeaponFire::PerformFire()
{
    AActor* OwnerActor = GetOwner();
    UWorld* World = GetWorld();

    if (!World ||
        !IsValid(OwnerActor) ||
        !IsValid(Weapon))
    {
        StopFiring();
        return;
    }

    if (Weapon->bIsReloading || !Weapon->HasAmmo())
    {
        StopFiring();
        return;
    }

    const float SafeWeaponRange =
        FMath::Max(1.0f, WeaponRange);

    const float SafeFireRate =
        FMath::Max(0.01f, Weapon->FireRate);

    const float CurrentTime =
        World->GetTimeSeconds();

    if (CurrentTime - LastFireTime < SafeFireRate)
    {
        return;
    }

    if (!Weapon->Fire())
    {
        StopFiring();
        return;
    }

    LastFireTime = CurrentTime;

    FVector Start;
    FRotator AimRotation;

    AController* OwnerController =
        OwnerActor->GetInstigatorController();

    if (OwnerController)
    {
        OwnerController->GetPlayerViewPoint(
            Start,
            AimRotation
        );
    }
    else
    {
        Start = OwnerActor->GetActorLocation();
        AimRotation = OwnerActor->GetActorRotation();
    }

    const FVector End =
        Start + (AimRotation.Vector() * SafeWeaponRange);

    FHitResult HitResult;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(OwnerActor);
    Params.AddIgnoredActor(Weapon);

    const bool bHit =
        World->LineTraceSingleByChannel(
            HitResult,
            Start,
            End,
            ECC_Visibility,
            Params
        );

    if (!bHit || !IsValid(HitResult.GetActor()))
    {
        return;
    }

    AActor* HitActor = HitResult.GetActor();

    URavenPlayerHealth* TargetHealth =
        HitActor->FindComponentByClass<URavenPlayerHealth>();

    if (TargetHealth)
    {
        TargetHealth->TakeDamage(Weapon->Damage);

        UE_LOG(
            LogTemp,
            Log,
            TEXT("Weapon hit: %s | Damage: %f"),
            *HitActor->GetName(),
            Weapon->Damage
        );
    }
}
