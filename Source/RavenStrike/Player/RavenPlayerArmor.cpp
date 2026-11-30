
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
        return 0.0f;
    }

    if (!FMath::IsFinite(MaxArmor))
    {
        MaxArmor = 100.0f;
    }

    MaxArmor = FMath::Max(0.0f, MaxArmor);

    if (!FMath::IsFinite(CurrentArmor))
    {
        CurrentArmor = MaxArmor;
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
    return FMath::IsFinite(CurrentArmor) &&
        CurrentArmor > 0.0f;
}
