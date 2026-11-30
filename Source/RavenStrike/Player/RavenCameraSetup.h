#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RavenCameraSetup.generated.h"

class UCameraComponent;
class USpringArmComponent;
class USkeletalMeshComponent;

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenCameraSetup : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenCameraSetup();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera")
    float ThirdPersonArmLength = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera")
    FVector FirstPersonOffset = FVector(0.0f, 0.0f, 65.0f);

    UFUNCTION(BlueprintCallable, Category="Camera")
    void SetupCameras();

    UFUNCTION(BlueprintCallable, Category="Camera")
    void SwitchView();

    UFUNCTION(BlueprintCallable, Category="Camera")
    void ActivateCurrentCamera();

    UFUNCTION(BlueprintPure, Category="Camera")
    bool IsFirstPerson() const;

protected:
    UPROPERTY()
    TObjectPtr<UCameraComponent> FirstPersonCamera;

    UPROPERTY()
    TObjectPtr<UCameraComponent> ThirdPersonCamera;

    UPROPERTY()
    TObjectPtr<USpringArmComponent> CameraBoom;

    UPROPERTY()
    TObjectPtr<USkeletalMeshComponent> CharacterMesh;

    bool bIsFirstPerson = false;
};
