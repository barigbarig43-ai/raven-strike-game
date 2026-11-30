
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

    // رقم الفريق الفائز.
    UPROPERTY(
        BlueprintReadOnly,
        Replicated,
        Category = "Match"
    )
    int32 WinningTeamId = 0;

    // هل انتهت المباراة؟
    UPROPERTY(
        BlueprintReadOnly,
        Replicated,
        Category = "Match"
    )
    bool bMatchEnded = false;

    // تسجيل الفريق الفائز.
    void SetWinningTeam(int32 TeamId);

    // التحقق من انتهاء المباراة.
    bool HasMatchEnded() const;

    // الحصول على رقم الفريق الفائز.
    int32 GetWinningTeamId() const;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;
};
