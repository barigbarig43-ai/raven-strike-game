
#include "RavenPlayerArmor.h"

#include "GameFramework/Actor.h"
#include "Net/UnrealNetwork.h"

URavenPlayerArmor::URavenPlayerArmor()
{
    PrimaryComponentTick.bCanEverTick = false;

    SetIsReplicatedByDefault(true);
}

void URavenPlayerArmor::BeginPlay()
{
    Super::BeginPlay();

    AActor* OwnerActor = GetOwner();

    if (!IsValid(OwnerActor) || !OwnerActor->HasAuthority())
    {
        return;
    }

    MaxArmor = FMath::IsFinite(MaxArmor)
        ? FMath::Max(0.0f, MaxArmor)
        : 100.0f;

    CurrentArmor = MaxArmor;
}

void URavenPlayerArmor::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(URavenPlayerArmor, MaxArmor);
    DOREPLIFETIME(URavenPlayerArmor, CurrentArmor);
}

void URavenPlayerArmor::RestoreArmor(float SavedArmor)
{
    AActor* OwnerActor = GetOwner();

    if (!IsValid(OwnerActor) ||
        !OwnerActor->HasAuthority() ||
        !FMath::IsFinite(SavedArmor))
    {
        return;
    }

    if (!FMath::IsFinite(MaxArmor))
    {
        MaxArmor = 100.0f;
    }

    MaxArmor = FMath::Max(0.0f, MaxArmor);

    CurrentArmor = FMath::Clamp(
        SavedArmor,
        0.0f,
        MaxArmor
    );

    OwnerActor->ForceNetUpdate();
}

float URavenPlayerArmor::AbsorbDamage(float DamageAmount)
{
    AActor* OwnerActor = GetOwner();

    if (!IsValid(OwnerActor) ||
        !OwnerActor->HasAuthority() ||
        !FMath::IsFinite(DamageAmount) ||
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

    OwnerActor->ForceNetUpdate();

    return RemainingDamage;
}

bool URavenPlayerArmor::HasArmor() const
{
    return FMath::IsFinite(CurrentArmor) &&
        CurrentArmor > 0.0f;
}
