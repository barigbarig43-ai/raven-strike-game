#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RavenPlayerCharacter.generated.h"

class URavenPlayerHealth;
class URavenPlayerArmor;

UCLASS()
class RAVENSTRIKE_API ARavenPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ARavenPlayerCharacter();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    virtual void SetupPlayerInputComponent(
        UInputComponent* PlayerInputComponent
    ) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float WalkSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float CrouchSpeed = 150.0f;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    TObjectPtr<URavenPlayerHealth> PlayerHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    TObjectPtr<URavenPlayerArmor> PlayerArmor;
};
