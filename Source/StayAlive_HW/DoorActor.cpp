// DoorActor.cpp
#include "DoorActor.h"
#include "MyNPC.h"
#include "Kismet/GameplayStatics.h"
#include "Engine/World.h"
#include "TimerManager.h"

ADoorActor::ADoorActor()
{
    PrimaryActorTick.bCanEverTick = true;

    DoorMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("DoorMesh"));
    RootComponent = DoorMesh;
}

void ADoorActor::BeginPlay()
{
    Super::BeginPlay();
    
    // Отключаем всех NPC при старте
    TArray<AActor*> FoundNPCs;
    UGameplayStatics::GetAllActorsOfClass(GetWorld(), AMyNPC::StaticClass(), FoundNPCs);
    for (AActor* Actor : FoundNPCs)
    {
        AMyNPC* NPC = Cast<AMyNPC>(Actor);
        if (NPC)
        {
            NPC->SetActorHiddenInGame(true);
            NPC->SetActorEnableCollision(false);
            NPC->SetActorTickEnabled(false);
        }
    }

    ClosedLocation = GetActorLocation();
    TargetLocation = ClosedLocation + OpenOffset;

    // Таймер на открытие двери через DelayBeforeOpen секунд
    GetWorldTimerManager().SetTimerForNextTick([this]()
        {
            GetWorldTimerManager().SetTimerForNextTick([this]()
                {
                    FTimerHandle Handle;
                    GetWorldTimerManager().SetTimer(
                        Handle,
                        FTimerDelegate::CreateUObject(this, &ADoorActor::OpenDoor),
                        DelayBeforeOpen,
                        false
                    );
                });
        });
}

void ADoorActor::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (bIsOpening)
    {
        FVector Current = GetActorLocation();
        FVector NewLocation = FMath::VInterpConstantTo(Current, TargetLocation, DeltaTime, OpenSpeed);
        SetActorLocation(NewLocation);

        if (FVector::Dist(NewLocation, TargetLocation) < 1.f)
        {
            bIsOpening = false;
            ActivateNPCs();
        }
    }
}

void ADoorActor::OpenDoor()
{
    bIsOpening = true;
}

void ADoorActor::ActivateNPCs()
{
    UWorld* World = GetWorld();
    if (!World) return;

    // Ищем всех NPC на уровне
    TArray<AActor*> FoundNPCs;
    UGameplayStatics::GetAllActorsOfClass(World, AMyNPC::StaticClass(), FoundNPCs);

    for (AActor* Actor : FoundNPCs)
    {
        AMyNPC* NPC = Cast<AMyNPC>(Actor);
        if (NPC)
        {
            // Активируем NPC
            NPC->SetActorHiddenInGame(false);
            NPC->SetActorEnableCollision(true);
            NPC->SetActorTickEnabled(true);

            // Можно сбросить логику, если нужно
            NPC->bIsAttacking = false;
            NPC->bIsRunning = false;
        }
    }
}

