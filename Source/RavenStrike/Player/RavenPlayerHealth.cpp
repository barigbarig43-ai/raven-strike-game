
#include "RavenPlayerHealth.h"

#include "RavenPlayerArmor.h"
#include "GameFramework/Actor.h"

URavenPlayerHealth::URavenPlayerHealth()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenPlayerHealth::BeginPlay()
{
    Super::BeginPlay();

    MaxHealth = FMath::IsFinite(MaxHealth)
        ? FMath::Max(1.0f, MaxHealth)
        : 100.0f;

    CurrentHealth = MaxHealth;

    bDeathEventTriggered = false;
}

void URavenPlayerHealth::TakeDamage(float DamageAmount)
{
    if (!FMath::IsFinite(DamageAmount) ||
        DamageAmount <= 0.0f ||
        IsDead())
    {
        return;
    }

    AActor* OwnerActor = GetOwner();

    if (IsValid(OwnerActor))
    {
        URavenPlayerArmor* Armor =
            OwnerActor->FindComponentByClass<URavenPlayerArmor>();

        if (IsValid(Armor))
        {
            DamageAmount = Armor->AbsorbDamage(DamageAmount);
        }
    }

    if (!FMath::IsFinite(DamageAmount) ||
        DamageAmount <= 0.0f)
    {
        return;
    }

    if (!FMath::IsFinite(MaxHealth))
    {
        MaxHealth = 100.0f;
    }

    MaxHealth = FMath::Max(1.0f, MaxHealth);

    if (!FMath::IsFinite(CurrentHealth))
    {
        CurrentHealth = MaxHealth;
    }

    CurrentHealth = FMath::Clamp(
        CurrentHealth - DamageAmount,
        0.0f,
        MaxHealth
    );

    if (IsDead() && !bDeathEventTriggered)
    {
        bDeathEventTriggered = true;

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("Player eliminated")
        );

        OnPlayerDied.Broadcast();
    }
}

void URavenPlayerHealth::Heal(float HealAmount)
{
    if (!FMath::IsFinite(HealAmount) ||
        HealAmount <= 0.0f ||
        IsDead())
    {
        return;
    }

    if (!FMath::IsFinite(MaxHealth))
    {
        MaxHealth = 100.0f;
    }

    MaxHealth = FMath::Max(1.0f, MaxHealth);

    if (!FMath::IsFinite(CurrentHealth))
    {
        CurrentHealth = 0.0f;
    }

    CurrentHealth = FMath::Clamp(
        CurrentHealth + HealAmount,
        0.0f,
        MaxHealth
    );
}

bool URavenPlayerHealth::IsDead() const
{
    return !FMath::IsFinite(CurrentHealth) ||
        CurrentHealth <= 0.0f;
}
