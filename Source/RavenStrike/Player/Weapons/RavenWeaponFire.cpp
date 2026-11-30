
#include "RavenWeaponFire.h"

#include "RavenWeaponBase.h"
#include "Player/RavenPlayerCharacter.h"
#include "Player/RavenPlayerHealth.h"
#include "Player/RavenCameraSetup.h"

#include "Engine/World.h"
#include "GameFramework/Actor.h"
#include "GameFramework/Controller.h"
#include "GameFramework/Pawn.h"
#include "TimerManager.h"
#include "Net/UnrealNetwork.h"

URavenWeaponFire::URavenWeaponFire()
{
    PrimaryComponentTick.bCanEverTick = false;

    SetIsReplicatedByDefault(true);
}

void URavenWeaponFire::EndPlay(
    const EEndPlayReason::Type EndPlayReason
)
{
    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            FireTimerHandle
        );

        GetWorld()->GetTimerManager().ClearTimer(
            LocalRecoilTimerHandle
        );
    }

    bIsFiring = false;

    Super::EndPlay(EndPlayReason);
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
    AActor* Owner = GetOwner();

    ARavenPlayerCharacter* Character =
        Cast<ARavenPlayerCharacter>(Owner);

    if (!IsValid(Owner) ||
        !IsValid(Character) ||
        Character->bIsEliminated)
    {
        return;
    }

    if (Owner->HasAuthority())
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
    AActor* Owner = GetOwner();

    ARavenPlayerCharacter* Character =
        Cast<ARavenPlayerCharacter>(Owner);

    if (!IsValid(Owner) ||
        !IsValid(Character) ||
        Character->bIsEliminated)
    {
        return;
    }

    if (Character->IsLocallyControlled())
    {
        if (IsValid(Weapon) &&
            !Weapon->bIsReloading &&
            Weapon->CurrentAmmo > 0)
        {
            ApplyLocalRecoil();

            if (GetWorld())
            {
                const float SafeFireRate =
                    FMath::Max(0.01f, Weapon->FireRate);

                GetWorld()->GetTimerManager().SetTimer(
                    LocalRecoilTimerHandle,
                    this,
                    &URavenWeaponFire::ApplyLocalRecoil,
                    SafeFireRate,
                    true,
                    SafeFireRate
                );
            }
        }
    }

    if (Owner->HasAuthority())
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
    AActor* Owner = GetOwner();

    if (!IsValid(Owner))
    {
        return;
    }

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            LocalRecoilTimerHandle
        );
    }

    if (Owner->HasAuthority())
    {
        ServerStopFiring_Implementation();
    }
    else
    {
        ServerStopFiring();
    }
}

void URavenWeaponFire::StopFiringOnServer()
{
    AActor* Owner = GetOwner();

    if (!IsValid(Owner) || !Owner->HasAuthority())
    {
        return;
    }

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            FireTimerHandle
        );

        GetWorld()->GetTimerManager().ClearTimer(
            LocalRecoilTimerHandle
        );
    }

    bIsFiring = false;

    Owner->ForceNetUpdate();
}

void URavenWeaponFire::ReloadWeapon()
{
    AActor* Owner = GetOwner();

    ARavenPlayerCharacter* Character =
        Cast<ARavenPlayerCharacter>(Owner);

    if (!IsValid(Owner) ||
        !IsValid(Character) ||
        Character->bIsEliminated)
    {
        return;
    }

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            LocalRecoilTimerHandle
        );
    }

    if (Owner->HasAuthority())
    {
        ServerReloadWeapon_Implementation();
    }
    else
    {
        ServerReloadWeapon();
    }
}

void URavenWeaponFire::ApplyLocalRecoil()
{
    AActor* Owner = GetOwner();

    ARavenPlayerCharacter* Character =
        Cast<ARavenPlayerCharacter>(Owner);

    if (!IsValid(Owner) ||
        !IsValid(Character) ||
        !Character->IsLocallyControlled() ||
        Character->bIsEliminated)
    {
        if (GetWorld())
        {
            GetWorld()->GetTimerManager().ClearTimer(
                LocalRecoilTimerHandle
            );
        }

        return;
    }

    if (!Character->PlayerCamera ||
        !IsValid(Weapon) ||
        Weapon->bIsReloading ||
        Weapon->CurrentAmmo <= 0)
    {
        if (GetWorld())
        {
            GetWorld()->GetTimerManager().ClearTimer(
                LocalRecoilTimerHandle
            );
        }

        return;
    }

    Character->PlayerCamera->ApplyRecoil();
}

void URavenWeaponFire::ServerFireWeapon_Implementation()
{
    PerformFire();
}

void URavenWeaponFire::ServerStartFiring_Implementation()
{
    AActor* Owner = GetOwner();

    ARavenPlayerCharacter* Character =
        Cast<ARavenPlayerCharacter>(Owner);

    if (!IsValid(Owner) ||
        !Owner->HasAuthority() ||
        !IsValid(Character) ||
        Character->bIsEliminated ||
        bIsFiring ||
        !IsValid(Weapon) ||
        Weapon->bIsReloading ||
        !Weapon->HasAmmo())
    {
        return;
    }

    bIsFiring = true;

    PerformFire();

    if (!bIsFiring || !GetWorld())
    {
        return;
    }

    const float SafeFireRate =
        FMath::Max(0.01f, Weapon->FireRate);

    GetWorld()->GetTimerManager().SetTimer(
        FireTimerHandle,
        this,
        &URavenWeaponFire::PerformFire,
        SafeFireRate,
        true
    );
}

void URavenWeaponFire::ServerStopFiring_Implementation()
{
    AActor* Owner = GetOwner();

    if (!IsValid(Owner) || !Owner->HasAuthority())
    {
        return;
    }

    bIsFiring = false;

    if (GetWorld())
    {
        GetWorld()->GetTimerManager().ClearTimer(
            FireTimerHandle
        );
    }
}

void URavenWeaponFire::ServerReloadWeapon_Implementation()
{
    AActor* Owner = GetOwner();

    ARavenPlayerCharacter* Character =
        Cast<ARavenPlayerCharacter>(Owner);

    if (!IsValid(Owner) ||
        !Owner->HasAuthority() ||
        !IsValid(Character) ||
        Character->bIsEliminated)
    {
        return;
    }

    ServerStopFiring_Implementation();

    if (IsValid(Weapon))
    {
        Weapon->ReloadWeapon();
    }
}

void URavenWeaponFire::PerformFire()
{
    AActor* Owner = GetOwner();

    ARavenPlayerCharacter* Character =
        Cast<ARavenPlayerCharacter>(Owner);

    if (!IsValid(Owner) ||
        !Owner->HasAuthority() ||
        !IsValid(Character) ||
        Character->bIsEliminated ||
        !GetWorld() ||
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

    const float SafeRange =
        FMath::Max(0.0f, WeaponRange);

    const float SafeFireRate =
        FMath::Max(0.01f, Weapon->FireRate);

    const float CurrentTime =
        GetWorld()->GetTimeSeconds();

    if (CurrentTime - LastFireTime < SafeFireRate)
    {
        return;
    }

    APawn* OwnerPawn = Cast<APawn>(Owner);

    if (!IsValid(OwnerPawn))
    {
        ServerStopFiring_Implementation();
        return;
    }

    AController* OwnerController =
        OwnerPawn->GetController();

    if (!IsValid(OwnerController))
    {
        ServerStopFiring_Implementation();
        return;
    }

    FVector ViewLocation;
    FRotator ViewRotation;

    OwnerController->GetPlayerViewPoint(
        ViewLocation,
        ViewRotation
    );

    const FVector TraceEnd =
        ViewLocation +
        ViewRotation.Vector() * SafeRange;

    FHitResult Hit;

    FCollisionQueryParams QueryParams;
    QueryParams.AddIgnoredActor(Owner);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(
        Hit,
        ViewLocation,
        TraceEnd,
        ECC_Visibility,
        QueryParams
    );

    if (!Weapon->Fire())
    {
        ServerStopFiring_Implementation();
        return;
    }

    LastFireTime = CurrentTime;

    if (bHit && IsValid(Hit.GetActor()))
    {
        URavenPlayerHealth* TargetHealth =
            Hit.GetActor()->FindComponentByClass<URavenPlayerHealth>();

        if (TargetHealth)
        {
            TargetHealth->TakeDamage(Weapon->Damage);
        }
    }

    if (!Weapon->HasAmmo())
    {
        ServerStopFiring_Implementation();
    }
}
