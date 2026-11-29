#include "RavenStrike.h"

IMPLEMENT_PRIMARY_GAME_MODULE(
    FRavenStrikeModule,
    RavenStrike,
    "RavenStrike"
);

void FRavenStrikeModule::StartupModule()
{
    UE_LOG(LogTemp, Display, TEXT("RAVEN STRIKE Module Started"));
}

void FRavenStrikeModule::ShutdownModule()
{
    UE_LOG(LogTemp, Display, TEXT("RAVEN STRIKE Module Shutdown"));
}
