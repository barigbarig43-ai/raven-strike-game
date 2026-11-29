#include "RavenWeaponDamage.h"
#include "Kismet/GameplayStatics.h"

URavenWeaponDamage::URavenWeaponDamage()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenWeaponDamage::ApplyWeaponDamage(AActor* TargetActor)
{
    if (!IsValid(TargetActor))
    {
        return;
    }

    UGameplayStatics::ApplyDamage(
        TargetActor,
        BaseDamage,
        GetOwner() ? GetOwner()->GetInstigatorController() : nullptr,
        GetOwner(),
        nullptr
    );

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Weapon damage applied: %s"),
        *TargetActor->GetName()
    );
}
