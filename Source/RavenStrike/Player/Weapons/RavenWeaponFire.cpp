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

    if (!GetWorld() || !IsValid(OwnerActor))
    {
        return;
    }

    ARavenWeaponBase* Weapon =
        OwnerActor->FindComponentByClass<ARavenWeaponBase>();

    if (!Weapon)
    {
        UE_LOG(LogTemp, Warning, TEXT("Weapon not found"));
        return;
    }

    if (!Weapon->Fire())
    {
        return;
    }

    FVector Start = OwnerActor->GetActorLocation();
    FVector Forward = OwnerActor->GetActorForwardVector();
    FVector End = Start + (Forward * WeaponRange);

    FHitResult HitResult;

    FCollisionQueryParams Params;
    Params.AddIgnoredActor(OwnerActor);

    bool bHit = GetWorld()->LineTraceSingleByChannel(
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
            TEXT("Hit: %s | Damage: %f"),
            *HitActor->GetName(),
            Damage
        );
    }
}
