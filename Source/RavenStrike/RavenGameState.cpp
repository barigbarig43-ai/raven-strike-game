
#include "RavenGameState.h"

#include "Net/UnrealNetwork.h"

ARavenGameState::ARavenGameState()
{
    WinningTeamId = 0;
    bMatchEnded = false;
}

void ARavenGameState::SetWinningTeam(int32 TeamId)
{
    if (!HasAuthority() || bMatchEnded || TeamId <= 0)
    {
        return;
    }

    WinningTeamId = TeamId;
    bMatchEnded = true;

    ForceNetUpdate();
}

bool ARavenGameState::HasMatchEnded() const
{
    return bMatchEnded;
}

int32 ARavenGameState::GetWinningTeamId() const
{
    return WinningTeamId;
}

void ARavenGameState::GetLifetimeReplicatedProps(
    TArray<FLifetimeProperty>& OutLifetimeProps
) const
{
    Super::GetLifetimeReplicatedProps(OutLifetimeProps);

    DOREPLIFETIME(ARavenGameState, WinningTeamId);
    DOREPLIFETIME(ARavenGameState, bMatchEnded);
}
