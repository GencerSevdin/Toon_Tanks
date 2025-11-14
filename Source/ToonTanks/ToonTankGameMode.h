// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "GameFramework/GameModeBase.h"
#include "ToonTankGameMode.generated.h"

/**
 * 
 */
UCLASS()
class TOONTANKS_API AToonTankGameMode : public AGameModeBase
{
	GENERATED_BODY()
	public:
	UFUNCTION(BlueprintImplementableEvent)
	void  GameOver(bool bWonGame);
	void ActorDied(AActor* DeadActor);
	protected:
	virtual void BeginPlay() override;
	virtual void Tick(float DeltaTime) override;
	UFUNCTION(BlueprintImplementableEvent)
	void StartGame();
	UFUNCTION(BlueprintImplementableEvent)
	void EndGame();
	
	
private:
	class ATank* Tank;
	class AToonTankPlayerController* ToonTankPlayerController;
	//Oyuna baslamadan once geri sayim ekliyoruz
	float StartDelay= 3.f;
	
	
	void HandleGameStart();
int32 TargetTowers = 0;
int32 GetTargetTowerCount();
};
































































































