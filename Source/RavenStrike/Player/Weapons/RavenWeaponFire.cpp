#include "RavenWeaponFire.h"
#include "Engine/World.h"
#include "DrawDebugHelpers.h"
#include "GameFramework/Actor.h"

URavenWeaponFire::URavenWeaponFire()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenWeaponFire::FireWeapon()
{
    if (!GetWorld())
    {
        return;
    }

    AActor* OwnerActor = GetOwner();

    if (!OwnerActor)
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

    if (bHit)
    {
        UE_LOG(LogTemp, Log, TEXT("Weapon hit: %s"), *HitResult.GetActor()->GetName());
    }
}
