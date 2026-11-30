
#include "RavenPlayerArmor.h"

URavenPlayerArmor::URavenPlayerArmor()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerArmor::BeginPlay()
{
    Super::BeginPlay();

    MaxArmor = FMath::IsFinite(MaxArmor)
        ? FMath::Max(0.0f, MaxArmor)
        : 100.0f;

    CurrentArmor = MaxArmor;
}

float URavenPlayerArmor::AbsorbDamage(float DamageAmount)
{
    if (!FMath::IsFinite(DamageAmount) ||
        DamageAmount <= 0.0f)
    {
        return FMath::Max(0.0f, DamageAmount);
    }

    CurrentArmor = FMath::Clamp(
        CurrentArmor,
        0.0f,
        MaxArmor
    );

    const float AbsorbedDamage = FMath::Min(
        CurrentArmor,
        DamageAmount
    );

    CurrentArmor -= AbsorbedDamage;

    CurrentArmor = FMath::Clamp(
        CurrentArmor,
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
