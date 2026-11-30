
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "RavenGameMode.generated.h"

class ARavenPlayerCharacter;
class APlayerController;
class AController;

// بيانات اللاعب التي سيحفظها الخادم عند انقطاع الاتصال.
USTRUCT(BlueprintType)
struct FPlayerReconnectSnapshot
{
    GENERATED_BODY()

    // حالة الفريق
    UPROPERTY()
    int32 TeamId = 0;

    // حالة اللاعب
    UPROPERTY()
    float CurrentHealth = 100.0f;

    UPROPERTY()
    float CurrentArmor = 100.0f;

    UPROPERTY()
    bool bWasEliminated = false;

    // حالة السلاح والذخيرة
    UPROPERTY()
    bool bHadWeapon = false;

    UPROPERTY()
    FString WeaponName = TEXT("AK");

    UPROPERTY()
    int32 CurrentAmmo = 30;

    UPROPERTY()
    int32 ReserveAmmo = 120;

    // موقع اللاعب واتجاهه
    UPROPERTY()
    FVector Location = FVector::ZeroVector;

    UPROPERTY()
    FRotator Rotation = FRotator::ZeroRotator;

    // صلاحية بيانات الحفظ
    UPROPERTY()
    bool bIsValid = false;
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
    // الفرق الحالية
    TMap<int32, TArray<TWeakObjectPtr<ARavenPlayerCharacter>>> Teams;

    // اللاعبون الأحياء المتصلون فقط
    TSet<TWeakObjectPtr<ARavenPlayerCharacter>> AlivePlayers;

    TMap<TWeakObjectPtr<AController>,
         TWeakObjectPtr<ARavenPlayerCharacter>> PlayerCharacters;

    // بيانات إعادة الاتصال، مفتاحها هو معرف الحساب الموثق.
    // لا تستخدم اسم اللاعب أو معرفاً يرسله العميل كهوية موثوقة.
    TMap<FString, FPlayerReconnectSnapshot> ReconnectSnapshots;

    // وقت انتهاء مهلة العودة لكل حساب.
    TMap<FString, double> ReconnectExpiryTimes;

    int32 NextTeamId = 1;

    int32 ParticipatingTeams = 0;

    bool bWinnerDeclared = false;
};
