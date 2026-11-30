#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RavenWeaponReload.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenWeaponReload : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenWeaponReload();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    int32 MagazineCapacity = 30;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    int32 CurrentAmmo = 30;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    int32 ReserveAmmo = 120;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float ReloadDuration = 2.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
    bool bIsReloading = false;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void ReloadWeapon();

    UFUNCTION(BlueprintPure, Category="Weapon")
    bool CanReload() const;
};
