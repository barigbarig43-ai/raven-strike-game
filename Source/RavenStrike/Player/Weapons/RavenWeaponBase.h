
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "TimerManager.h"
#include "RavenWeaponSnapshot.h"
#include "RavenWeaponBase.generated.h"

class UStaticMeshComponent;

UCLASS()
class RAVENSTRIKE_API ARavenWeaponBase : public AActor
{
    GENERATED_BODY()

public:
    ARavenWeaponBase();

protected:
    virtual void BeginPlay() override;

    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;

    void FinishReload();

public:
    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category="Weapon"
    )
    TObjectPtr<UStaticMeshComponent> WeaponMesh;

private:
    FTimerHandle ReloadTimerHandle;

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    FString WeaponName = TEXT("AK");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    int32 MagazineCapacity = 30;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon", Replicated)
    int32 CurrentAmmo = 30;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon", Replicated)
    int32 ReserveAmmo = 120;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float Damage = 25.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float FireRate = 0.1f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float ReloadDuration = 2.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon", Replicated)
    bool bIsReloading = false;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    bool Fire();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void ReloadWeapon();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void CancelReload();

    UFUNCTION(BlueprintCallable, Category="Weapon|Reconnect")
    void RestoreWeaponState(
        int32 SavedCurrentAmmo,
        int32 SavedReserveAmmo
    );

    // التقاط بيانات السلاح لحفظها عند انقطاع الاتصال.
    void CaptureWeaponState(
        FPlayerWeaponSnapshot& OutSnapshot
    ) const;

    // تطبيق بيانات السلاح المحفوظة عند إعادة الاتصال.
    void ApplyWeaponSnapshot(
        const FPlayerWeaponSnapshot& Snapshot
    );

    UFUNCTION(BlueprintPure, Category="Weapon")
    bool HasAmmo() const;
};
