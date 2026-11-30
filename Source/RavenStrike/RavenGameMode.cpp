
#include "RavenGameMode.h"

#include "RavenGameState.h"
#include "Player/RavenPlayerCharacter.h"
#include "Player/RavenPlayerController.h"

#include "GameFramework/PlayerController.h"
#include "GameFramework/Controller.h"

ARavenGameMode::ARavenGameMode()
{
    DefaultPawnClass = ARavenPlayerCharacter::StaticClass();
    PlayerControllerClass = ARavenPlayerController::StaticClass();
    GameStateClass = ARavenGameState::StaticClass();

    MaxPlayersPerTeam = 5;
}

void ARavenGameMode::PostLogin(APlayerController* NewPlayer)
{
    Super::PostLogin(NewPlayer);
}

void ARavenGameMode::OnRestartPlayer(AController* NewPlayer)
{
    Super::OnRestartPlayer(NewPlayer);

    if (!HasAuthority() || !IsValid(NewPlayer))
    {
        return;
    }

    ARavenPlayerCharacter* Player =
        Cast<ARavenPlayerCharacter>(NewPlayer->GetPawn());

    if (!IsValid(Player))
    {
        UE_LOG(
            LogTemp,
            Warning,
            TEXT("RAVEN STRIKE: Player pawn is not ready.")
        );

        return;
    }

    // حفظ مرجع الشخصية المرتبطة بوحدة التحكم.
    PlayerCharacters.Add(NewPlayer, Player);

    // منع إنشاء فريق جديد للاعب لديه فريق بالفعل.
    if (Player->TeamId > 0)
    {
        return;
    }

    const int32 AssignedTeamId = AssignPlayerToTeam(Player);

    if (AssignedTeamId <= 0)
    {
        return;
    }

    Player->TeamId = AssignedTeamId;
    Player->ForceNetUpdate();

    if (!Player->bIsEliminated)
    {
        AlivePlayers.Add(Player);
    }

    UE_LOG(
        LogTemp,
        Log,
        TEXT("RAVEN STRIKE: Player assigned to Team %d."),
        AssignedTeamId
    );

    CheckForWinner();
}

int32 ARavenGameMode::AssignPlayerToTeam(
    ARavenPlayerCharacter* Player
)
{
    if (!HasAuthority() || !IsValid(Player))
    {
        return 0;
    }

    for (auto& Team : Teams)
    {
        int32 ValidMembers = 0;

        for (const TWeakObjectPtr<ARavenPlayerCharacter>& Member
            : Team.Value)
        {
            if (Member.IsValid())
            {
                ++ValidMembers;
            }
        }

        if (ValidMembers < MaxPlayersPerTeam)
        {
            Team.Value.Add(Player);
            return Team.Key;
        }
    }

    const int32 NewTeamId = NextTeamId++;

    TArray<TWeakObjectPtr<ARavenPlayerCharacter>> NewTeam;
    NewTeam.Add(Player);

    Teams.Add(NewTeamId, MoveTemp(NewTeam));

    ++ParticipatingTeams;

    UE_LOG(
        LogTemp,
        Log,
        TEXT("RAVEN STRIKE: Team %d created."),
        NewTeamId
    );

    return NewTeamId;
}

bool ARavenGameMode::TeamHasAlivePlayers(int32 TeamId) const
{
    const TArray<TWeakObjectPtr<ARavenPlayerCharacter>>* TeamMembers =
        Teams.Find(TeamId);

    if (!TeamMembers)
    {
        return false;
    }

    for (const TWeakObjectPtr<ARavenPlayerCharacter>& Member
        : *TeamMembers)
    {
        ARavenPlayerCharacter* Player = Member.Get();

        if (IsValid(Player)
            && !Player->bIsEliminated
            && AlivePlayers.Contains(Member))
        {
            return true;
        }
    }

    return false;
}

void ARavenGameMode::NotifyPlayerEliminated(
    ARavenPlayerCharacter* EliminatedPlayer
)
{
    if (!HasAuthority() || !IsValid(EliminatedPlayer))
    {
        return;
    }

    AlivePlayers.Remove(EliminatedPlayer);

    UE_LOG(
        LogTemp,
        Log,
        TEXT("RAVEN STRIKE: Player eliminated from Team %d."),
        EliminatedPlayer->TeamId
    );

    CheckForWinner();
}

void ARavenGameMode::Logout(AController* Exiting)
{
    if (HasAuthority() && IsValid(Exiting))
    {
        const TWeakObjectPtr<AController> ControllerKey(Exiting);

        TWeakObjectPtr<ARavenPlayerCharacter>* FoundPlayer =
            PlayerCharacters.Find(ControllerKey);

        ARavenPlayerCharacter* Player =
            FoundPlayer ? FoundPlayer->Get() : nullptr;

        // استخدام الشخصية المحفوظة حتى لو فقدت وحدة التحكم امتلاكها.
        if (IsValid(Player))
        {
            AlivePlayers.Remove(Player);

            TArray<TWeakObjectPtr<ARavenPlayerCharacter>>* TeamMembers =
                Teams.Find(Player->TeamId);

            if (TeamMembers)
            {
                TeamMembers->RemoveAll(
                    [Player](
                        const TWeakObjectPtr<ARavenPlayerCharacter>& Member
                    )
                    {
                        return !Member.IsValid()
                            || Member.Get() == Player;
                    }
                );
            }

            UE_LOG(
                LogTemp,
                Log,
                TEXT("RAVEN STRIKE: Player disconnected from Team %d."),
                Player->TeamId
            );
        }

        PlayerCharacters.Remove(ControllerKey);
    }

    Super::Logout(Exiting);

    CheckForWinner();
}

void ARavenGameMode::CheckForWinner()
{
    if (!HasAuthority()
        || bWinnerDeclared
        || ParticipatingTeams < 2)
    {
        return;
    }

    int32 AliveTeamCount = 0;
    int32 WinningTeamId = 0;

    for (const auto& Team : Teams)
    {
        if (TeamHasAlivePlayers(Team.Key))
        {
            ++AliveTeamCount;
            WinningTeamId = Team.Key;
        }
    }

    if (AliveTeamCount == 0)
    {
        bWinnerDeclared = true;

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("RAVEN STRIKE: Match ended. No winning team.")
        );

        return;
    }

    if (AliveTeamCount == 1)
    {
        bWinnerDeclared = true;

        if (ARavenGameState* MatchState =
            Cast<ARavenGameState>(GameState))
        {
            MatchState->SetWinningTeam(WinningTeamId);
        }

        UE_LOG(
            LogTemp,
            Warning,
            TEXT("RAVEN STRIKE: TEAM %d WINS THE MATCH!"),
            WinningTeamId
        );
    }
}
