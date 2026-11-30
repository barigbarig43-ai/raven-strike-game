
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "RavenGameState.generated.h"

USTRUCT(BlueprintType)
struct FTeamAliveCount
{
    GENERATED_BODY()

    UPROPERTY(BlueprintReadOnly, Category="Teams")
    int32 TeamId = 0;

    UPROPERTY(BlueprintReadOnly, Category="Teams")
    int32 AlivePlayers = 0;
};

UCLASS()
class RAVENSTRIKE_API ARavenGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    ARavenGameState();

    UPROPERTY(
        BlueprintReadOnly,
        ReplicatedUsing=OnRep_WinningTeamId,
        Category="Match"
    )
    int32 WinningTeamId = 0;

    UPROPERTY(
        BlueprintReadOnly,
        ReplicatedUsing=OnRep_MatchEnded,
        Category="Match"
    )
    bool bMatchEnded = false;

    UPROPERTY(
        BlueprintReadOnly,
        Replicated,
        Category="Teams"
    )
    int32 MaxPlayersPerTeam = 5;

    UPROPERTY(
        BlueprintReadOnly,
        Replicated,
        Category="Teams"
    )
    TArray<FTeamAliveCount> TeamAliveCounts;

    UFUNCTION(BlueprintCallable, Category="Match")
    void SetWinningTeam(int32 TeamId);

    // إنهاء المباراة دون إعلان فريق فائز.
    UFUNCTION(BlueprintCallable, Category="Match")
    void EndMatchWithoutWinner();

    UFUNCTION(BlueprintPure, Category="Match")
    bool HasMatchEnded() const;

    UFUNCTION(BlueprintPure, Category="Match")
    int32 GetWinningTeamId() const;

    UFUNCTION(BlueprintCallable, Category="Teams")
    void SetTeamAliveCount(int32 TeamId, int32 AliveCount);

    UFUNCTION(BlueprintPure, Category="Teams")
    int32 GetTeamAliveCount(int32 TeamId) const;

protected:
    UFUNCTION()
    void OnRep_WinningTeamId();

    UFUNCTION()
    void OnRep_MatchEnded();

    void NotifyMatchFinishedIfReady();

    UFUNCTION(BlueprintImplementableEvent, Category="Match")
    void OnMatchFinished(int32 TeamId);

private:
    bool bMatchFinishedEventTriggered = false;

public:
    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;
};
