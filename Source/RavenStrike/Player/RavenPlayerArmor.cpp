#include "RavenPlayerArmor.h"

URavenPlayerArmor::URavenPlayerArmor()
{
    PrimaryComponentTick.bCanEverTick = false;
}

float URavenPlayerArmor::AbsorbDamage(float DamageAmount)
{
    if (DamageAmount <= 0.0f)
    {
        return 0.0f;
    }

    float AbsorbedDamage = FMath::Min(CurrentArmor, DamageAmount);

    CurrentArmor = FMath::Clamp(
        CurrentArmor - AbsorbedDamage,
        0.0f,
        MaxArmor
    );

    float RemainingDamage = DamageAmount - AbsorbedDamage;

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Remaining armor: %f"),
        CurrentArmor
    );

    return RemainingDamage;
}
