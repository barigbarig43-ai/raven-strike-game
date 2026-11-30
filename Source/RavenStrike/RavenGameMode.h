
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RavenGameMode.generated.h"

class ARavenPlayerCharacter;
class APlayerController;
class AController;

UCLASS()
class RAVENSTRIKE_API ARavenGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ARavenGameMode();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Teams")
    int32 MaxPlayersPerTeam = 5;

    virtual void InitGameState() override;

    virtual void PostLogin(APlayerController* NewPlayer) override;

    virtual void OnRestartPlayer(AController* NewPlayer) override;

    virtual void Logout(AController* Exiting) override;

    void NotifyPlayerEliminated(
        ARavenPlayerCharacter* EliminatedPlayer
    );

protected:
    int32 AssignPlayerToTeam(
        ARavenPlayerCharacter* Player
    );

    bool TeamHasAlivePlayers(int32 TeamId) const;

    void UpdateTeamAliveCount(int32 TeamId);

    void CheckForWinner();

private:
    TMap<int32, TArray<TWeakObjectPtr<ARavenPlayerCharacter>>> Teams;

    TSet<TWeakObjectPtr<ARavenPlayerCharacter>> AlivePlayers;

    TMap<TWeakObjectPtr<AController>,
         TWeakObjectPtr<ARavenPlayerCharacter>> PlayerCharacters;

    int32 NextTeamId = 1;

    int32 ParticipatingTeams = 0;

    bool bWinnerDeclared = false;
};
