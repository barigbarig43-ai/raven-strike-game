#include "RavenWeaponFire.h"
#include "RavenWeaponBase.h"
#include "RavenPlayerHealth.h"
#include "Engine/World.h"
#include "GameFramework/Actor.h"

URavenWeaponFire::URavenWeaponFire()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenWeaponFire::FireWeapon()
{
    AActor* OwnerActor = GetOwner();

    if (!GetWorld() || !IsValid(OwnerActor) || !IsValid(Weapon))
    {
        return;
    }

    const float CurrentTime = GetWorld()->GetTimeSeconds();

    if (CurrentTime - LastFireTime < FireRate)
    {
        return;
    }

    if (!Weapon->Fire())
    {
        return;
    }

    LastFireTime = CurrentTime;

    FVector Start = OwnerActor->GetActorLocation();
    FVector Forward = OwnerActor->GetActorForwardVector();
    FVector End = Start + (Forward * WeaponRange);

    FHitResult HitResult;
    FCollisionQueryParams Params;
    Params.AddIgnoredActor(OwnerActor);
    Params.AddIgnoredActor(Weapon);

    const bool bHit = GetWorld()->LineTraceSingleByChannel(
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
        TargetHealth->TakeDamage(Damage);

        UE_LOG(
            LogTemp,
            Log,
            TEXT("Weapon hit: %s | Damage: %f"),
            *HitActor->GetName(),
            Damage
        );
    }
}
