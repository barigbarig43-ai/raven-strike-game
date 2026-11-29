#include "RavenGameMode.h"
#include "Player/RavenPlayerCharacter.h"
#include "Player/RavenPlayerController.h"

ARavenGameMode::ARavenGameMode()
{
    DefaultPawnClass = ARavenPlayerCharacter::StaticClass();

    PlayerControllerClass = ARavenPlayerController::StaticClass();
}
