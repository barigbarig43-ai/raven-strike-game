#pragma once

#include "CoreMinimal.h"
#include "Components/ActorComponent.h"
#include "RavenCameraComponent.generated.h"

UENUM(BlueprintType)
enum class ERavenCameraMode : uint8
{
    FirstPerson,
    ThirdPerson
};

UCLASS(ClassGroup=(Custom), meta=(BlueprintSpawnableComponent))
class RAVENSTRIKE_API URavenCameraComponent : public UActorComponent
{
    GENERATED_BODY()

public:
    URavenCameraComponent();

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Camera")
    ERavenCameraMode CameraMode = ERavenCameraMode::ThirdPerson;

    UFUNCTION(BlueprintCallable, Category="Camera")
    void SwitchCamera();

    UFUNCTION(BlueprintCallable, Category="Camera")
    void SetCameraMode(ERavenCameraMode NewMode);
};
