#include "RavenPlayerArmor.h"

URavenPlayerArmor::URavenPlayerArmor()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerArmor::AbsorbDamage(float DamageAmount)
{
    if (DamageAmount <= 0.0f || CurrentArmor <= 0.0f)
    {
        return;
    }

    CurrentArmor = FMath::Clamp(
        CurrentArmor - DamageAmount,
        0.0f,
        MaxArmor
    );

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Remaining armor: %f"),
        CurrentArmor
    );
}
