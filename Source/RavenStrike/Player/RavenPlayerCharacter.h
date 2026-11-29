#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RavenPlayerCharacter.generated.h"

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
        class UInputComponent* PlayerInputComponent
    ) override;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float WalkSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float SprintSpeed = 650.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "Movement")
    float CrouchSpeed = 150.0f;
};
