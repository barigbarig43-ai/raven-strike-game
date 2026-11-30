
#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "TimerManager.h"
#include "RavenPlayerMovement.generated.h"

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenPlayerMovement : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenPlayerMovement();

protected:
    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;

public:
    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float WalkSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float SprintSpeed = 650.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float CrouchSpeed = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float SlideSpeed = 850.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float SlideDuration = 0.8f;

    UFUNCTION(BlueprintCallable, Category="Movement")
    void SetSprinting(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="Movement")
    void SetCrouching(bool bEnabled);

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StartSliding();

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StopSliding();

private:
    bool bWantsToSprint = false;
    bool bIsSliding = false;

    float PreviousGroundFriction = 0.0f;
    float PreviousBrakingDeceleration = 0.0f;

    FTimerHandle SlideTimerHandle;

    void FinishSliding();
};
