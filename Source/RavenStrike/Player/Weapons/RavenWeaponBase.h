#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "RavenWeaponBase.generated.h"

UCLASS()
class RAVENSTRIKE_API ARavenWeaponBase : public AActor
{
    GENERATED_BODY()

public:
    ARavenWeaponBase();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    FString WeaponName = TEXT("Raven Rifle");

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    int32 MagazineCapacity = 30;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
    int32 CurrentAmmo = 30;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float Damage = 25.0f;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    virtual void Fire();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    virtual void Reload();
};
