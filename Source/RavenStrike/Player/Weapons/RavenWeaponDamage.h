#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RavenWeaponDamage.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenWeaponDamage : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenWeaponDamage();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Weapon")
    float BaseDamage = 25.0f;

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void ApplyWeaponDamage(AActor* TargetActor);
};
