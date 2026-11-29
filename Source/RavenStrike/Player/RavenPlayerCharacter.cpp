#include "RavenPlayerCharacter.h"
#include "RavenPlayerHealth.h"
#include "RavenPlayerArmor.h"
#include "RavenPlayerMovement.h"
#include "GameFramework/CharacterMovementComponent.h"

ARavenPlayerCharacter::ARavenPlayerCharacter()
{
    PrimaryActorTick.bCanEverTick = true;

    PlayerHealth = CreateDefaultSubobject<URavenPlayerHealth>(
        TEXT("PlayerHealth")
    );

    PlayerArmor = CreateDefaultSubobject<URavenPlayerArmor>(
        TEXT("PlayerArmor")
    );

    PlayerMovement = CreateDefaultSubobject<URavenPlayerMovement>(
        TEXT("PlayerMovement")
    );

    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;
    GetCharacterMovement()->MaxWalkSpeedCrouched = CrouchSpeed;
}

void ARavenPlayerCharacter::BeginPlay()
{
    Super::BeginPlay();

    GetCharacterMovement()->MaxWalkSpeed = WalkSpeed;

    if (PlayerMovement)
    {
        PlayerMovement->WalkSpeed = WalkSpeed;
        PlayerMovement->SprintSpeed = SprintSpeed;
        PlayerMovement->CrouchSpeed = CrouchSpeed;
    }
}

void ARavenPlayerCharacter::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
}

void ARavenPlayerCharacter::SetupPlayerInputComponent(
    UInputComponent* PlayerInputComponent
)
{
    Super::SetupPlayerInputComponent(PlayerInputComponent);
}
