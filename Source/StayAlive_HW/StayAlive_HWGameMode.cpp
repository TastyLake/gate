// Copyright Epic Games, Inc. All Rights Reserved.

#include "StayAlive_HWGameMode.h"
#include "StayAlive_HWCharacter.h"
#include "Blueprint/UserWidget.h"
#include "Kismet/GameplayStatics.h"
#include "UObject/ConstructorHelpers.h"

AStayAlive_HWGameMode::AStayAlive_HWGameMode()
{
	// set default pawn class to our Blueprinted character
	static ConstructorHelpers::FClassFinder<APawn> PlayerPawnBPClass(TEXT("/Game/ThirdPerson/Blueprints/BP_ThirdPersonCharacter"));
	if (PlayerPawnBPClass.Class != NULL)
	{
		DefaultPawnClass = PlayerPawnBPClass.Class;
	}
	PrimaryActorTick.bCanEverTick = true;
	GameTime = 0.f;
	PlayerHealth = 5;
	bIsGameOver = false;
}
void AStayAlive_HWGameMode::BeginPlay()
{
    Super::BeginPlay();
}

void AStayAlive_HWGameMode::Tick(float DeltaTime)
{
    Super::Tick(DeltaTime);

    if (!bIsGameOver)
    {
        GameTime += DeltaTime;
    }
}

void AStayAlive_HWGameMode::DecreasePlayerHealth()
{
    if (bIsGameOver) return;

    PlayerHealth--;

    UE_LOG(LogTemp, Warning, TEXT("Player Health: %d"), PlayerHealth);

    if (PlayerHealth <= 0)
    {
        bIsGameOver = true;
        ShowScoreWidget();
    }
}

void AStayAlive_HWGameMode::ShowScoreWidget()
{
    int32 FinalScore = FMath::RoundToInt(GameTime) * 10;
    UE_LOG(LogTemp, Warning, TEXT("Final Score: %d"), FinalScore);

    // Ставим игру на паузу
    UGameplayStatics::SetGamePaused(GetWorld(), true);

    // Показываем виджет счёта
    if (ScoreWidgetClass)
    {
        UUserWidget* ScoreWidget = CreateWidget<UUserWidget>(GetWorld(), ScoreWidgetClass);
        if (ScoreWidget)
        {
            ScoreWidget->AddToViewport();
        }
    }
}