
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameStateBase.h"
#include "RavenGameState.generated.h"

UCLASS()
class RAVENSTRIKE_API ARavenGameState : public AGameStateBase
{
    GENERATED_BODY()

public:
    ARavenGameState();

    UPROPERTY(
        BlueprintReadOnly,
        ReplicatedUsing = OnRep_WinningTeamId,
        Category = "Match"
    )
    int32 WinningTeamId = 0;

    UPROPERTY(
        BlueprintReadOnly,
        ReplicatedUsing = OnRep_MatchEnded,
        Category = "Match"
    )
    bool bMatchEnded = false;

    UFUNCTION(BlueprintCallable, Category = "Match")
    void SetWinningTeam(int32 TeamId);

    UFUNCTION(BlueprintPure, Category = "Match")
    bool HasMatchEnded() const;

    UFUNCTION(BlueprintPure, Category = "Match")
    int32 GetWinningTeamId() const;

protected:
    UFUNCTION()
    void OnRep_WinningTeamId();

    UFUNCTION()
    void OnRep_MatchEnded();

    // حدث يمكن تنفيذه في Blueprint عند انتهاء المباراة.
    UFUNCTION(BlueprintImplementableEvent, Category = "Match")
    void OnMatchFinished(int32 TeamId);

public:
    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;
};
