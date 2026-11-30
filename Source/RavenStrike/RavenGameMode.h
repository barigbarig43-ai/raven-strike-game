
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "Weapons/RavenWeaponSnapshot.h"
#include "RavenGameMode.generated.h"

class ARavenPlayerCharacter;
class APlayerController;
class AController;

// بيانات اللاعب المحفوظة عند انقطاع الاتصال.
USTRUCT(BlueprintType)
struct FPlayerReconnectSnapshot
{
    GENERATED_BODY()

    UPROPERTY()
    int32 TeamId = 0;

    UPROPERTY()
    float CurrentHealth = 100.0f;

    UPROPERTY()
    float CurrentArmor = 100.0f;

    UPROPERTY()
    bool bWasEliminated = false;

    UPROPERTY()
    bool bHadWeapon = false;

    UPROPERTY()
    FPlayerWeaponSnapshot Weapon;

    UPROPERTY()
    FVector Location = FVector::ZeroVector;

    UPROPERTY()
    FRotator Rotation = FRotator::ZeroRotator;

    UPROPERTY()
    FRotator ControlRotation = FRotator::ZeroRotator;

    UPROPERTY()
    bool bIsValid = false;
};

// عضوية الحساب في الفريق مستقلة عن شخصية اللاعب.
USTRUCT()
struct FPlayerTeamMembership
{
    GENERATED_BODY()

    UPROPERTY()
    int32 TeamId = 0;

    UPROPERTY()
    bool bReconnectPending = false;

    UPROPERTY()
    bool bEliminated = false;
};

UCLASS()
class RAVENSTRIKE_API ARavenGameMode : public AGameModeBase
{
    GENERATED_BODY()

public:
    ARavenGameMode();

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Teams")
    int32 MaxPlayersPerTeam = 5;

    UPROPERTY(EditDefaultsOnly, BlueprintReadOnly, Category="Reconnect")
    float ReconnectTimeout = 120.0f;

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

    TMap<
        TWeakObjectPtr<AController>,
        TWeakObjectPtr<ARavenPlayerCharacter>
    > PlayerCharacters;

    TMap<FString, FPlayerReconnectSnapshot> ReconnectSnapshots;

    TMap<FString, double> ReconnectExpiryTimes;

    TMap<FString, FPlayerTeamMembership> AccountTeamMemberships;

    int32 NextTeamId = 1;

    int32 ParticipatingTeams = 0;

    bool bWinnerDeclared = false;
};
