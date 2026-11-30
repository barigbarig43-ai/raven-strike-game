#include "RavenWeaponDamage.h"

#include "Player/RavenPlayerHealth.h"
#include "GameFramework/Actor.h"

URavenWeaponDamage::URavenWeaponDamage()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenWeaponDamage::ApplyWeaponDamage(AActor* TargetActor)
{
    if (!IsValid(TargetActor) || BaseDamage <= 0.0f)
    {
        return;
    }

    URavenPlayerHealth* TargetHealth =
        TargetActor->FindComponentByClass<URavenPlayerHealth>();

    if (!TargetHealth)
    {
        return;
    }

    TargetHealth->TakeDamage(BaseDamage);

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Weapon damage applied: %s | Damage: %f"),
        *TargetActor->GetName(),
        BaseDamage
    );
}
