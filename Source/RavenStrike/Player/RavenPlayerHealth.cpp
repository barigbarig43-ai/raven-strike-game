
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

    MaxHealth = FMath::Max(1.0f, MaxHealth);
    CurrentHealth = MaxHealth;

    bDeathEventTriggered = false;
}

void URavenPlayerHealth::TakeDamage(float DamageAmount)
{
    if (DamageAmount <= 0.0f || IsDead())
    {
        return;
    }

    AActor* OwnerActor = GetOwner();

    if (OwnerActor)
    {
        URavenPlayerArmor* Armor =
            OwnerActor->FindComponentByClass<URavenPlayerArmor>();

        if (Armor)
        {
            DamageAmount = Armor->AbsorbDamage(DamageAmount);
        }
    }

    if (DamageAmount <= 0.0f)
    {
        return;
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
