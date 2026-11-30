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

    // الحد الأقصى للاعبين في الفريق الواحد.
    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Teams")
    int32 MaxPlayersPerTeam = 5;

    // تسجيل اللاعب عند دخوله المباراة.
    virtual void PostLogin(APlayerController* NewPlayer) override;

    // معالجة خروج اللاعب من المباراة.
    virtual void Logout(AController* Exiting) override;

    // استدعاؤها عند إقصاء اللاعب.
    void NotifyPlayerEliminated(
        ARavenPlayerCharacter* EliminatedPlayer
    );

protected:
    // تعيين اللاعب إلى فريق.
    int32 AssignPlayerToTeam(
        ARavenPlayerCharacter* Player
    );

    // التحقق من وجود لاعبين أحياء في الفريق.
    bool TeamHasAlivePlayers(int32 TeamId) const;

    // التحقق من الفريق الفائز.
    void CheckForWinner();

private:
    // الفرق واللاعبون المنضمون إليها.
    TMap<int32, TArray<TWeakObjectPtr<ARavenPlayerCharacter>>> Teams;

    // اللاعبون الأحياء.
    TSet<TWeakObjectPtr<ARavenPlayerCharacter>> AlivePlayers;

    // رقم الفريق التالي.
    int32 NextTeamId = 1;

    // عدد الفرق التي شاركت في المباراة.
    int32 ParticipatingTeams = 0;

    // يمنع إعلان الفوز أكثر من مرة.
    bool bWinnerDeclared = false;
};
