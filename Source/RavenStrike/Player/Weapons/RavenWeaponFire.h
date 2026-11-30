
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "RavenWeaponFire.generated.h"

class ARavenWeaponBase;
class URavenCameraSetup;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenWeaponFire : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenWeaponFire();

protected:
    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float WeaponRange = 10000.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
    TObjectPtr<ARavenWeaponBase> Weapon;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon", Replicated)
    bool bIsFiring = false;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void FireWeapon();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StartFiring();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StopFiring();

    // إيقاف إطلاق النار مباشرة من الخادم دون RPC.
    UFUNCTION(BlueprintCallable, Category="Weapon|Reconnect")
    void StopFiringOnServer();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void ReloadWeapon();

private:
    UFUNCTION(Server, Reliable)
    void ServerFireWeapon();

    UFUNCTION(Server, Reliable)
    void ServerStartFiring();

    UFUNCTION(Server, Reliable)
    void ServerStopFiring();

    UFUNCTION(Server, Reliable)
    void ServerReloadWeapon();

    float LastFireTime = -1000.0f;

    FTimerHandle FireTimerHandle;

    FTimerHandle LocalRecoilTimerHandle;

    void PerformFire();

    void ApplyLocalRecoil();
};
