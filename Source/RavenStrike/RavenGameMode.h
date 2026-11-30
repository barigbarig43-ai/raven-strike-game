
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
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
    FString WeaponName = TEXT("AK");

    UPROPERTY()
    int32 CurrentAmmo = 30;

    UPROPERTY()
    int32 ReserveAmmo = 120;

    UPROPERTY()
    FVector Location = FVector::ZeroVector;

    UPROPERTY()
    FRotator Rotation = FRotator::ZeroRotator;

    // اتجاه تحكم اللاعب والكاميرا.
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

    // مدة السماح بإعادة الاتصال بالثواني.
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
    // الشخصيات الموجودة حالياً في كل فريق.
    TMap<int32, TArray<TWeakObjectPtr<ARavenPlayerCharacter>>> Teams;

    // اللاعبون الأحياء والمتصلون فقط.
    TSet<TWeakObjectPtr<ARavenPlayerCharacter>> AlivePlayers;

    // ربط الاتصال الحالي بشخصية اللاعب.
    TMap<
        TWeakObjectPtr<AController>,
        TWeakObjectPtr<ARavenPlayerCharacter>
    > PlayerCharacters;

    // بيانات اللاعب المحفوظة، بمفتاح معرف الحساب الموثق.
    TMap<FString, FPlayerReconnectSnapshot> ReconnectSnapshots;

    // وقت انتهاء مهلة إعادة الاتصال لكل حساب.
    TMap<FString, double> ReconnectExpiryTimes;

    // عضوية الفريق وحالة الإقصاء مستقلة عن شخصية اللاعب.
    TMap<FString, FPlayerTeamMembership> AccountTeamMemberships;

    int32 NextTeamId = 1;

    int32 ParticipatingTeams = 0;

    bool bWinnerDeclared = false;
};
