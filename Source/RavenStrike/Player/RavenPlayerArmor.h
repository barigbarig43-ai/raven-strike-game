
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RavenPlayerArmor.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenPlayerArmor : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenPlayerArmor();

protected:
    virtual void BeginPlay() override;

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Armor", Replicated)
    float MaxArmor = 100.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Armor", Replicated)
    float CurrentArmor = 100.0f;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    UFUNCTION(BlueprintCallable, Category="Armor")
    float AbsorbDamage(float DamageAmount);

    UFUNCTION(BlueprintCallable, Category="Armor|Reconnect")
    void RestoreArmor(float SavedArmor);

    UFUNCTION(BlueprintPure, Category="Armor")
    bool HasArmor() const;
};
