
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

    // تشغيل الحدث على الخادم أيضًا.
    OnMatchFinished(WinningTeamId);
}

void ARavenGameState::OnRep_WinningTeamId()
{
    // تتم مزامنة رقم الفريق الفائز عبر الشبكة.
}

void ARavenGameState::OnRep_MatchEnded()
{
    if (bMatchEnded && WinningTeamId > 0)
    {
        OnMatchFinished(WinningTeamId);
    }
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
