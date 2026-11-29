#include "RavenCameraComponent.h"

URavenCameraComponent::URavenCameraComponent()
{
    PrimaryComponentTick.bCanEverTick = false;
}

void URavenCameraComponent::SwitchCamera()
{
    CameraMode =
        CameraMode == ERavenCameraMode::ThirdPerson
        ? ERavenCameraMode::FirstPerson
        : ERavenCameraMode::ThirdPerson;
}

void URavenCameraComponent::SetCameraMode(ERavenCameraMode NewMode)
{
    CameraMode = NewMode;
}
