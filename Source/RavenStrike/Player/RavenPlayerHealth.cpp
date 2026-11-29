#include "RavenPlayerHealth.h"

URavenPlayerHealth::URavenPlayerHealth()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerHealth::TakeDamage(float DamageAmount)
{
    if (DamageAmount <= 0.0f || IsDead())
    {
        return;
    }

    CurrentHealth = FMath::Clamp(
        CurrentHealth - DamageAmount,
        0.0f,
        MaxHealth
    );

    if (IsDead())
    {
        UE_LOG(LogTemp, Warning, TEXT("Player eliminated"));
    }
}

void URavenPlayerHealth::Heal(float HealAmount)
{
    if (HealAmount <= 0.0f || IsDead())
    {
        return;
    }

    CurrentHealth = FMath::Clamp(
        CurrentHealth + HealAmount,
        0.0f,
        MaxHealth
    );
}

bool URavenPlayerHealth::IsDead() const
{
    return CurrentHealth <= 0.0f;
}
