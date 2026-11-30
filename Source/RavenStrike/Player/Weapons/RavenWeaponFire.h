#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "RavenWeaponFire.generated.h"

class ARavenWeaponBase;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenWeaponFire : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenWeaponFire();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float FireRate = 0.1f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float WeaponRange = 10000.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float Damage = 25.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
    TObjectPtr<ARavenWeaponBase> Weapon;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void FireWeapon();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StartFiring();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StopFiring();

private:
    float LastFireTime = -1000.0f;

    bool bIsFiring = false;

    FTimerHandle FireTimerHandle;

    void PerformFire();
};
