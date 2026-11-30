
#include "RavenPlayerArmor.h"

URavenPlayerArmor::URavenPlayerArmor()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerArmor::BeginPlay()
{
    Super::BeginPlay();

    MaxArmor = FMath::Max(0.0f, MaxArmor);
    CurrentArmor = MaxArmor;
}

float URavenPlayerArmor::AbsorbDamage(float DamageAmount)
{
    if (DamageAmount <= 0.0f)
    {
        return 0.0f;
    }

    const float AbsorbedDamage = FMath::Min(
        CurrentArmor,
        DamageAmount
    );

    CurrentArmor = FMath::Clamp(
        CurrentArmor - AbsorbedDamage,
        0.0f,
        MaxArmor
    );

    const float RemainingDamage =
        DamageAmount - AbsorbedDamage;

    UE_LOG(
        LogTemp,
        Log,
        TEXT("Current Armor: %f"),
        CurrentArmor
    );

    return RemainingDamage;
}

bool URavenPlayerArmor::HasArmor() const
{
    return CurrentArmor > 0.0f;
}
