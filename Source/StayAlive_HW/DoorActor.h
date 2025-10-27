// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Actor.h"
#include "DoorActor.generated.h"

UCLASS()
class STAYALIVE_HW_API ADoorActor : public AActor
{
	GENERATED_BODY()
	
public:	
	// Sets default values for this actor's properties
	ADoorActor();

protected:
    virtual void BeginPlay() override;
    virtual void Tick(float DeltaTime) override;

public:
    // Статическая меш-дверь
    UPROPERTY(VisibleAnywhere)
    UStaticMeshComponent* DoorMesh;

    // Позиции для открытия
    UPROPERTY(EditAnywhere, Category = "Door")
    FVector OpenOffset = FVector(-400.f, 0.f, 0.f); // движение справа налево

    // Скорость открытия
    UPROPERTY(EditAnywhere, Category = "Door")
    float OpenSpeed = 80.f;

    // Время, через которое начнёт открываться
    UPROPERTY(EditAnywhere, Category = "Door")
    float DelayBeforeOpen = 8.f;

    // Класс NPC для спавна
    UPROPERTY(EditAnywhere, Category = "Spawn")
    TSubclassOf<AActor> NPCClass;

private:
    FVector ClosedLocation;
    FVector TargetLocation;
    bool bIsOpening = false;

    void OpenDoor();
    void ActivateNPCs();
};