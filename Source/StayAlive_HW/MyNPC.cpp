// MyNPC.cpp
#include "MyNPC.h"
#include "GameFramework/CharacterMovementComponent.h"
#include "StayAlive_HWGameMode.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"

AMyNPC::AMyNPC()
{
    PrimaryActorTick.bCanEverTick = true;
}

void AMyNPC::BeginPlay()
{
    Super::BeginPlay();

    PlayerPawn = UGameplayStatics::GetPlayerPawn(GetWorld(), 0);
}

void AMyNPC::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);
    if (!PlayerPawn) return;

    float Distance = FVector::Dist(PlayerPawn->GetActorLocation(), GetActorLocation());

    if (bIsAttacking) return; // не атакуем во время атаки

    if (Distance > AttackDistance)
    {
        bIsKick = false;
        bIsPunch = false;
        bIsRunning = true;
        MoveToPlayer();
    }
    else
    {
        bIsRunning = false;
        PerformAttack();
    }
    // --- Поворот к игроку ---
    FVector ToPlayer = PlayerPawn->GetActorLocation() - GetActorLocation();
    ToPlayer.Z = 0;
    FRotator LookAtRotation = FRotationMatrix::MakeFromX(ToPlayer).Rotator();
    FRotator NewRotation = FMath::RInterpTo(GetActorRotation(), LookAtRotation, DeltaTime, 5.0f);
    SetActorRotation(NewRotation);
}

void AMyNPC::MoveToPlayer()
{
    FVector Direction = (PlayerPawn->GetActorLocation() - GetActorLocation()).GetSafeNormal();
    AddMovementInput(Direction, 0.8f);
}

void AMyNPC::PerformAttack()
{
    bIsAttacking = true;
    bIsRunning = false;
    bIsPunch = false;
    bIsKick = false;

    int32 AttackType = FMath::RandRange(0, 1); // 0 - рука, 1 - нога

    if (AttackType == 0)
    {
        bIsPunch = true;
    }
    else
    {
        bIsKick = true;
    }
    AStayAlive_HWGameMode* GM = Cast<AStayAlive_HWGameMode>(UGameplayStatics::GetGameMode(GetWorld()));
    if (GM)
    {
        GM->DecreasePlayerHealth();
    }

    GetWorldTimerManager().SetTimer(
        AttackTimerHandle,
        FTimerDelegate::CreateLambda([this]()
            {
                bIsPunch = false;
                bIsKick = false;
                bIsAttacking = false;
                bIsRunning = true; // ✅ сразу возвращаемся к бегу
            }),
        1.4f,
        false
    );

}
