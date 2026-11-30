
#include "RavenMatchHUD.h"

#include "RavenGameState.h"
#include "Player/RavenPlayerCharacter.h"
#include "GameFramework/PlayerController.h"

ARavenMatchHUD::ARavenMatchHUD()
{
}

void ARavenMatchHUD::BeginPlay()
{
    Super::BeginPlay();
}

void ARavenMatchHUD::DrawHUD()
{
    Super::DrawHUD();

    if (!Canvas)
    {
        return;
    }

    DrawMatchInformation();
    DrawTeamInformation();
    DrawWinnerInformation();
}

void ARavenMatchHUD::DrawMatchInformation()
{
    const float ScreenWidth = Canvas->SizeX;

    DrawText(
        TEXT("RAVEN STRIKE"),
        FLinearColor::White,
        ScreenWidth * 0.5f - 100.0f,
        40.0f,
        nullptr,
        1.5f,
        false
    );
}

void ARavenMatchHUD::DrawTeamInformation()
{
    ARavenPlayerCharacter* Player =
        Cast<ARavenPlayerCharacter>(GetOwningPawn());

    if (!IsValid(Player))
    {
        return;
    }

    ARavenGameState* MatchState =
        GetWorld()
        ? GetWorld()->GetGameState<ARavenGameState>()
        : nullptr;

    const FString TeamText = FString::Printf(
        TEXT("TEAM: %d"),
        Player->TeamId
    );

    DrawText(
        TeamText,
        FLinearColor::White,
        40.0f,
        90.0f,
        nullptr,
        1.2f,
        false
    );

    if (IsValid(MatchState) && Player->TeamId > 0)
    {
        const int32 AliveCount =
            MatchState->GetTeamAliveCount(Player->TeamId);

        const int32 MaxPlayers =
            FMath::Max(1, MatchState->MaxPlayersPerTeam);

        const FString AliveText = FString::Printf(
            TEXT("TEAM ALIVE: %d / %d"),
            AliveCount,
            MaxPlayers
        );

        DrawText(
            AliveText,
            FLinearColor::Green,
            40.0f,
            120.0f,
            nullptr,
            1.2f,
            false
        );
    }
}

void ARavenMatchHUD::DrawWinnerInformation()
{
    ARavenGameState* MatchState =
        GetWorld()
        ? GetWorld()->GetGameState<ARavenGameState>()
        : nullptr;

    if (!IsValid(MatchState) || !MatchState->HasMatchEnded())
    {
        return;
    }

    const FString WinnerText = FString::Printf(
        TEXT("TEAM %d WINS!"),
        MatchState->GetWinningTeamId()
    );

    DrawText(
        WinnerText,
        FLinearColor::Yellow,
        Canvas->SizeX * 0.5f - 120.0f,
        Canvas->SizeY * 0.5f,
        nullptr,
        2.0f,
        false
    );
}
