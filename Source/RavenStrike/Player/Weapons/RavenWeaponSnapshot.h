#pragma once

#include "CoreMinimal.h"
#include "RavenWeaponSnapshot.generated.h"

class ARavenWeaponBase;

USTRUCT(BlueprintType)
struct FPlayerWeaponSnapshot
{
    GENERATED_BODY()

    UPROPERTY()
    TSubclassOf<ARavenWeaponBase> WeaponClass = nullptr;

    UPROPERTY()
    FString WeaponName = TEXT("AK");

    UPROPERTY()
    int32 MagazineCapacity = 30;

    UPROPERTY()
    int32 CurrentAmmo = 30;

    UPROPERTY()
    int32 ReserveAmmo = 120;

    UPROPERTY()
    float Damage = 25.0f;

    UPROPERTY()
    float FireRate = 0.1f;

    UPROPERTY()
    float ReloadDuration = 2.0f;

    UPROPERTY()
    bool bIsValid = false;
};
