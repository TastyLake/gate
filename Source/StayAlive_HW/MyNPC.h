// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/Character.h"
#include "MyNPC.generated.h"

UCLASS()
class STAYALIVE_HW_API AMyNPC : public ACharacter
{
	GENERATED_BODY()

public:
	// Sets default values for this character's properties
	AMyNPC();

protected:
    virtual void BeginPlay() override;

public:
    virtual void Tick(float DeltaTime) override;

    UPROPERTY(BlueprintReadWrite, Category = "Animation")
    bool bIsRunning = false;

    UPROPERTY(BlueprintReadWrite, Category = "Animation")
    bool bIsPunch = false;

    UPROPERTY(BlueprintReadWrite, Category = "Animation")
    bool bIsKick = false;

    bool bIsAttacking = false;


private:
    APawn* PlayerPawn;

    UPROPERTY(EditAnywhere, Category = "AI")
    float AttackDistance = 100.f; // 1 метр = 100 см

    UPROPERTY(EditAnywhere, Category = "AI")
    float MoveSpeed = 200.f;

    void MoveToPlayer();
    void PerformAttack();

    FTimerHandle AttackTimerHandle;
};
