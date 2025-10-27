// Copyright Epic Games, Inc. All Rights Reserved.

#pragma once

#include "CoreMinimal.h"
#include "Blueprint/UserWidget.h"
#include "GameFramework/GameModeBase.h"
#include "StayAlive_HWGameMode.generated.h"

UCLASS(minimalapi)
class AStayAlive_HWGameMode : public AGameModeBase
{
	GENERATED_BODY()

public:
	AStayAlive_HWGameMode();

    virtual void Tick(float DeltaTime) override;

    void DecreasePlayerHealth(); // вызов при атаке NPC
    void ShowScoreWidget();      // показать результат

    UPROPERTY(EditAnywhere, BlueprintReadWrite, Category = "UI")
    TSubclassOf<UUserWidget> ScoreWidgetClass;

protected:
    virtual void BeginPlay() override;

private:
    float GameTime;     // время в секундах
    int32 PlayerHealth; // здоровье игрока
    bool bIsGameOver;
};




