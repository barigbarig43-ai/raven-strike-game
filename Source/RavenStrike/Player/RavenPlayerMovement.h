#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RavenPlayerMovement.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenPlayerMovement : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenPlayerMovement();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float WalkSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float SprintSpeed = 650.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float CrouchSpeed = 150.0f;

    UFUNCTION(BlueprintCallable, Category="Movement")
    void SetSprinting(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="Movement")
    void SetCrouching(bool bEnabled);

private:
    bool bWantsToSprint = false;
};
