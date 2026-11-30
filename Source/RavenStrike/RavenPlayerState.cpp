
#include "RavenPlayerState.h"

#include "Net/UnrealNetwork.h"

ARavenPlayerState::ARavenPlayerState()
{
    TeamId = 0;
    bReconnectPending = false;
    bPlayerEliminated = false;
}

void ARavenPlayerState::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ARavenPlayerState, TeamId);
    DOREPLIFETIME(ARavenPlayerState, bReconnectPending);
    DOREPLIFETIME(ARavenPlayerState, bPlayerEliminated);
}
