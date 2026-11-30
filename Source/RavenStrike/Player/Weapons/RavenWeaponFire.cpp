
#include "RavenWeaponFire.h"

#include "RavenWeaponBase.h"
#include "Player/RavenPlayerHealth.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "Net/UnrealNetwork.h"
#include "TimerManager.h"

URavenWeaponFire::URavenWeaponFire()
{
    PrimaryComponentTick.bCanEverTick = false;

    SetIsReplicatedByDefault(true);
}

void URavenWeaponFire::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(
        URavenWeaponFire,
        bIsFiring
    );
}

void URavenWeaponFire::FireWeapon()
{
    if (GetOwner() && GetOwner()->HasAuthority())
    {
        PerformFire();
    }
    else
    {
        ServerFireWeapon();
    }
}

void URavenWeaponFire::StartFiring()
{
    if (GetOwner() && GetOwner()->HasAuthority())
    {
        ServerStartFiring_Implementation();
    }
    else
    {
        ServerStartFiring();
    }
}

void URavenWeaponFire::StopFiring()
{
    if (GetOwner() && GetOwner()->HasAuthority())
    {
        ServerStopFiring_Implementation();
    }
    else
    {
        ServerStopFiring();
    }
}

void URavenWeaponFire::ReloadWeapon()
{
    if (GetOwner() && GetOwner()->HasAuthority())
    {
        ServerReloadWeapon_Implementation();
    }
    else
    {
        ServerReloadWeapon();
    }
}

void URavenWeaponFire::ServerFireWeapon_Implementation()
{
    PerformFire();
}

void URavenWeaponFire::ServerStartFiring_Implementation()
{
    if (!GetOwner() ||
        !GetOwner()->HasAuthority() ||
        bIsFiring ||
        !IsValid(Weapon) ||
        Weapon->bIsReloading ||
        !Weapon->HasAmmo())
    {
        return;
    }

    UWorld* World = GetWorld();

    if (!World)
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
        ServerStopFiring_Implementation();
        return;
    }

    const float SafeFireRate =
        FMath::IsFinite(Weapon->FireRate)
            ? FMath::Max(0.01f, Weapon->FireRate)
            : 0.1f;

    World->GetTimerManager().SetTimer(
        FireTimerHandle,
        this,
        &URavenWeaponFire::PerformFire,
        SafeFireRate,
        true,
        SafeFireRate
    );
}

void URavenWeaponFire::ServerStopFiring_Implementation()
{
    bIsFiring = false;

    if (UWorld* World = GetWorld())
    {
        World->GetTimerManager().ClearTimer(
            FireTimerHandle
        );
    }
}

void URavenWeaponFire::ServerReloadWeapon_Implementation()
{
    if (!GetOwner() ||
        !GetOwner()->HasAuthority() ||
        !IsValid(Weapon))
    {
        return;
    }

    ServerStopFiring_Implementation();

    Weapon->ReloadWeapon();
}

void URavenWeaponFire::PerformFire()
{
    AActor* OwnerActor = GetOwner();
    UWorld* World = GetWorld();

    if (!World ||
        !IsValid(OwnerActor) ||
        !OwnerActor->HasAuthority() ||
        !IsValid(Weapon))
    {
        ServerStopFiring_Implementation();
        return;
    }

    if (Weapon->bIsReloading || !Weapon->HasAmmo())
    {
        ServerStopFiring_Implementation();
        return;
    }

    const float SafeWeaponRange =
        FMath::IsFinite(WeaponRange)
            ? FMath::Max(1.0f, WeaponRange)
            : 10000.0f;

    const float SafeFireRate =
        FMath::IsFinite(Weapon->FireRate)
            ? FMath::Max(0.01f, Weapon->FireRate)
            : 0.1f;

    const float CurrentTime = World->GetTimeSeconds();

    if (CurrentTime - LastFireTime < SafeFireRate)
    {
        return;
    }

    FVector Start;
    FRotator AimRotation;

    AController* OwnerController =
        OwnerActor->GetInstigatorController();

    if (!OwnerController)
    {
        APawn* OwnerPawn = Cast<APawn>(OwnerActor);

        if (IsValid(OwnerPawn))
        {
            OwnerController = OwnerPawn->GetController();
        }
    }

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

    const bool bHit = World->LineTraceSingleByChannel(
        HitResult,
        Start,
        End,
        ECC_Visibility,
        Params
    );

    if (!Weapon->Fire())
    {
        ServerStopFiring_Implementation();
        return;
    }

    LastFireTime = CurrentTime;

    if (!bHit || !IsValid(HitResult.GetActor()))
    {
        return;
    }

    AActor* HitActor = HitResult.GetActor();

    URavenPlayerHealth* TargetHealth =
        HitActor->FindComponentByClass<URavenPlayerHealth>();

    if (!IsValid(TargetHealth))
    {
        return;
    }

    TargetHealth->TakeDamage(Weapon->Damage);

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Weapon hit: %s | Damage: %f"),
        *HitActor->GetName(),
        Weapon->Damage
    );
}
