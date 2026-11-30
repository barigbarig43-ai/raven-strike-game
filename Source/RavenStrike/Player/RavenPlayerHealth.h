
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RavenPlayerHealth.generated.h"

DECLARE_DYNAMIC_MULTICAST_DELEGATE(FOnPlayerDied);

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenPlayerHealth : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenPlayerHealth();

protected:
    virtual void BeginPlay() override;

private:
    bool bDeathEventTriggered = false;

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Health", Replicated)
    float MaxHealth = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Health", Replicated)
    float CurrentHealth = 100.0f;

    UPROPERTY(BlueprintAssignable, Category="Health")
    FOnPlayerDied OnPlayerDied;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    UFUNCTION(BlueprintCallable, Category="Health")
    void TakeDamage(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category="Health")
    void Heal(float HealAmount);

    // استعادة الصحة من بيانات إعادة الاتصال على الخادم.
    UFUNCTION(BlueprintCallable, Category="Health|Reconnect")
    void RestoreHealth(float SavedHealth);

    UFUNCTION(BlueprintPure, Category="Health")
    bool IsDead() const;
};
