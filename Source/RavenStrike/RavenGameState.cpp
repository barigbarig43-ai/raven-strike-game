
#include "RavenGameState.h"

#include "Net/UnrealNetwork.h"

ARavenGameState::ARavenGameState()
{
    WinningTeamId = 0;
    bMatchEnded = false;
    MaxPlayersPerTeam = 5;
    bMatchFinishedEventTriggered = false;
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

    NotifyMatchFinishedIfReady();
}

void ARavenGameState::EndMatchWithoutWinner()
{
    if (!HasAuthority() || bMatchEnded)
    {
        return;
    }

    WinningTeamId = 0;
    bMatchEnded = true;

    ForceNetUpdate();

    UE_LOG(
        LogTemp,
        Warning,
        TEXT("RAVEN STRIKE: Match ended without a winner.")
    );
}

void ARavenGameState::SetTeamAliveCount(
    int32 TeamId,
    int32 AliveCount
)
{
    if (!HasAuthority() || TeamId <= 0)
    {
        return;
    }

    FTeamAliveCount* ExistingCount =
        TeamAliveCounts.FindByPredicate(
            [TeamId](const FTeamAliveCount& Entry)
            {
                return Entry.TeamId == TeamId;
            }
        );

    if (ExistingCount)
    {
        ExistingCount->AlivePlayers = FMath::Max(0, AliveCount);
    }
    else
    {
        FTeamAliveCount NewCount;
        NewCount.TeamId = TeamId;
        NewCount.AlivePlayers = FMath::Max(0, AliveCount);

        TeamAliveCounts.Add(NewCount);
    }

    ForceNetUpdate();
}

int32 ARavenGameState::GetTeamAliveCount(int32 TeamId) const
{
    const FTeamAliveCount* FoundCount =
        TeamAliveCounts.FindByPredicate(
            [TeamId](const FTeamAliveCount& Entry)
            {
                return Entry.TeamId == TeamId;
            }
        );

    return FoundCount ? FoundCount->AlivePlayers : 0;
}

void ARavenGameState::OnRep_WinningTeamId()
{
    NotifyMatchFinishedIfReady();
}

void ARavenGameState::OnRep_MatchEnded()
{
    NotifyMatchFinishedIfReady();
}

void ARavenGameState::NotifyMatchFinishedIfReady()
{
    if (!bMatchEnded || bMatchFinishedEventTriggered)
    {
        return;
    }

    bMatchFinishedEventTriggered = true;

    OnMatchFinished(WinningTeamId);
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
    DOREPLIFETIME(ARavenGameState, MaxPlayersPerTeam);
    DOREPLIFETIME(ARavenGameState, TeamAliveCounts);
}
