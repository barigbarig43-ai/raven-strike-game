
#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "RavenPlayerCharacter.generated.h"

class URavenPlayerHealth;
class URavenPlayerArmor;
class URavenPlayerMovement;
class URavenCameraSetup;
class URavenWeaponFire;
class ARavenWeaponBase;
class UInputComponent;

UCLASS()
class RAVENSTRIKE_API ARavenPlayerCharacter : public ACharacter
{
    GENERATED_BODY()

public:
    ARavenPlayerCharacter();

    // إنشاء السلاح الافتراضي للاعب الجديد بواسطة GameMode.
    void InitializeDefaultWeapon();

    // إيقاف أنظمة السلاح مباشرة على الخادم.
    void StopWeaponSystemsOnServer();

protected:
    virtual void BeginPlay() override;

    virtual void EndPlay(
        const EEndPlayReason::Type EndPlayReason
    ) override;

    virtual void PawnClientRestart() override;

    UFUNCTION()
    void OnRep_CurrentWeapon();

    UFUNCTION()
    void HandlePlayerDied();

    UFUNCTION()
    void OnRep_IsEliminated();

    void EquipWeapon(ARavenWeaponBase* NewWeapon);

    void ApplyEliminationState();

private:
    bool bSprintRequested = false;

    // يُحتفظ به للتوافق مع منطق الإعداد السابق.
    bool bSkipDefaultWeaponSpawn = false;

    void SetSprintRequested(bool bEnabled);

    UFUNCTION(Server, Reliable)
    void ServerSetSprinting(bool bEnabled);

    UFUNCTION(Server, Reliable)
    void ServerStartSliding();

    UFUNCTION(Server, Reliable)
    void ServerStopSliding();

public:
    virtual void SetupPlayerInputComponent(
        UInputComponent* PlayerInputComponent
    ) override;

    virtual void GetLifetimeReplicatedProps(
        TArray<FLifetimeProperty>& OutLifetimeProps
    ) const override;

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Replicated,
        Category="Player|Team"
    )
    int32 TeamId = 0;

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        ReplicatedUsing=OnRep_IsEliminated,
        Category="Player|Elimination"
    )
    bool bIsEliminated = false;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float WalkSpeed = 300.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float SprintSpeed = 650.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float CrouchSpeed = 150.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Movement")
    float JumpHeight = 600.0f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Jump")
    float GravityScale = 1.5f;

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category="Jump")
    float FallSpeed = 1200.0f;

    UPROPERTY(
        EditAnywhere,
        BlueprintReadWrite,
        Category="Weapon|Attachment"
    )
    FName WeaponAttachSocket = NAME_None;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    TObjectPtr<URavenPlayerHealth> PlayerHealth;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    TObjectPtr<URavenPlayerArmor> PlayerArmor;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    TObjectPtr<URavenPlayerMovement> PlayerMovement;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Player")
    TObjectPtr<URavenCameraSetup> PlayerCamera;

    UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category="Weapon")
    TObjectPtr<URavenWeaponFire> WeaponFire;

    UPROPERTY(
        VisibleAnywhere,
        BlueprintReadOnly,
        Category="Weapon",
        ReplicatedUsing=OnRep_CurrentWeapon
    )
    TObjectPtr<ARavenWeaponBase> CurrentWeapon;

    // يضبطه الخادم قبل BeginPlay عند استعادة اللاعب.
    void SetSkipDefaultWeaponSpawn(bool bSkip);

    // تطبيق حالة اللاعب المحفوظة بعد تهيئة الشخصية.
    bool RestorePlayerState(
        int32 SavedTeamId,
        float SavedHealth,
        float SavedArmor,
        int32 SavedCurrentAmmo,
        int32 SavedReserveAmmo,
        const FVector& SavedLocation,
        const FRotator& SavedRotation
    );

    UFUNCTION(BlueprintCallable, Category="Movement")
    void MoveForward(float Value);

    UFUNCTION(BlueprintCallable, Category="Movement")
    void MoveRight(float Value);

    void HandleJumpPressed();

    void HandleJumpReleased();

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StartCrouching();

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StopCrouching();

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StartSliding();

    UFUNCTION(BlueprintCallable, Category="Movement")
    void StopSliding();

    UFUNCTION(BlueprintCallable, Category="Camera")
    void ToggleCameraView();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StartWeaponFiring();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void StopWeaponFiring();

    UFUNCTION(BlueprintCallable, Category="Weapon")
    void ReloadWeapon();
};
