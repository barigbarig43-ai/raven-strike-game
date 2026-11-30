
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/PlayerState.h"
#include "RavenPlayerState.generated.h"

UCLASS()
class RAVENSTRIKE_API ARavenPlayerState : public APlayerState
{
    GENERATED_BODY()

public:
    ARavenPlayerState();

    // معرف الفريق الذي ينتمي إليه اللاعب.
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Player|Team")
    int32 TeamId = 0;

    // هل اللاعب مؤهل للعودة إلى المباراة؟
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Player|Reconnect")
    bool bReconnectPending = false;

    // هل اللاعب قد تم إقصاؤه؟
    UPROPERTY(Replicated, BlueprintReadOnly, Category="Player|Reconnect")
    bool bPlayerEliminated = false;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;
};
