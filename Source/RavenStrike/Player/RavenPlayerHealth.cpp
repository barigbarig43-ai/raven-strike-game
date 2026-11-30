
#include "RavenPlayerHealth.h"

#include "RavenPlayerArmor.h"
#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

URavenPlayerHealth::URavenPlayerHealth()
{
    PrimaryComponentTick.bCanEverTick = false;

    SetIsReplicatedByDefault(true);
}

void URavenPlayerHealth::BeginPlay()
{
    Super::BeginPlay();

    AActor* OwnerActor = GetOwner();

    if (!IsValid(OwnerActor) || !OwnerActor->HasAuthority())
    {
        return;
    }

    MaxHealth = FMath::IsFinite(MaxHealth)
        ? FMath::Max(1.0f, MaxHealth)
        : 100.0f;

    CurrentHealth = MaxHealth;

    bDeathEventTriggered = false;
}

void URavenPlayerHealth::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(URavenPlayerHealth, MaxHealth);
    DOREPLIFETIME(URavenPlayerHealth, CurrentHealth);
}

void URavenPlayerHealth::RestoreHealth(float SavedHealth)
{
    AActor* OwnerActor = GetOwner();

    if (!IsValid(OwnerActor) ||
        !OwnerActor->HasAuthority() ||
        !FMath::IsFinite(SavedHealth))
    {
        return;
    }

    if (!FMath::IsFinite(MaxHealth))
    {
        MaxHealth = 100.0f;
    }

    MaxHealth = FMath::Max(1.0f, MaxHealth);

    CurrentHealth = FMath::Clamp(
        SavedHealth,
        0.0f,
        MaxHealth
    );

    // لا نطلق حدث الموت أثناء الاستعادة.
    bDeathEventTriggered = CurrentHealth <= 0.0f;

    OwnerActor->ForceNetUpdate();
}

void URavenPlayerHealth::TakeDamage(float DamageAmount)
{
    AActor* OwnerActor = GetOwner();

    if (!IsValid(OwnerActor) ||
        !OwnerActor->HasAuthority() ||
        !FMath::IsFinite(DamageAmount) ||
        DamageAmount <= 0.0f ||
        IsDead())
    {
        return;
    }

    URavenPlayerArmor* Armor =
        OwnerActor->FindComponentByClass<URavenPlayerArmor>();

    if (IsValid(Armor))
    {
        DamageAmount = Armor->AbsorbDamage(DamageAmount);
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

    OwnerActor->ForceNetUpdate();
}

void URavenPlayerHealth::Heal(float HealAmount)
{
    AActor* OwnerActor = GetOwner();

    if (!IsValid(OwnerActor) ||
        !OwnerActor->HasAuthority() ||
        !FMath::IsFinite(HealAmount) ||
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

    OwnerActor->ForceNetUpdate();
}

bool URavenPlayerHealth::IsDead() const
{
    return !FMath::IsFinite(CurrentHealth) ||
        CurrentHealth <= 0.0f;
}
