// Fill out your copyright notice in the Description page of Project Settings.

#pragma once

#include "CoreMinimal.h"
#include "BasePawn.h"
#include "ToonTankGameMode.h"
#include "Tank.generated.h"

class UCameraComponent;
/**
 * 
 */
UCLASS()
class TOONTANKS_API ATank : public ABasePawn
{
	GENERATED_BODY()
public:
	ATank();
	//Called every frame
	virtual void Tick(float DeltaTime) override;
	
	virtual void SetupPlayerInputComponent(class UInputComponent* inputComponent) override;
	void HandleDestruction();
	
	void Fire();
	//TankPlayerController private olarak tanimlandigindan Getter islemi uygula. 
	APlayerController* GetTankPlayerController() const { return TankPlayerController; }
	bool bAlive = true;
protected:
	// Called when the game starts or when spawned
	virtual void BeginPlay() override;
private:
	UPROPERTY(EditAnywhere,  Category = Camera)
	class USpringArmComponent* SpringArm;
	UPROPERTY(EditAnywhere, Category = Camera)
	UCameraComponent* Camera;
	void Move(float Value);
	void Turn(float Value);
	FVector DeltaLocation;
	FRotator DeltaRotation;
	UPROPERTY(EditAnywhere, Category = Movement)
	float Speed = 400.0f;
	UPROPERTY(EditAnywhere, Category = Movement)
	float RotationSpeed = 50.0f;
	APlayerController* TankPlayerController;
	FRotator TurretRotation;
	FRotator LookAtRotation;
	UPROPERTY(EditAnywhere, Category = "Combat")
	float RemainingAmmo = 20;
	AToonTankGameMode* ToonTankGameMode;
	
	FTimerHandle FireRateTimerHandle;
	FTimerHandle RocketsTimerHandle;
	float FireRate = 2.f;
	bool bCanFire = true;
	void FirePressed();
	void ResetCanFire();
	void RocketSalvoPressed();
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* RocketPod_R;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* RocketPod_L;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* RocketSpawn_R;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* RocketSpawn_L;
	FVector RocketPos_R;
	FVector RocketPos_L;
	FRotator RocketRot_L;
	FRotator RocketRot_R;
	void RocketSpawner_L();
	TArray<FVector> SalvoSpawnLocations;
	TArray<FRotator>SalvoSpawnRotations;
	int32 SalvoSpawnIndex;
	UPROPERTY(EditAnywhere, Category="Salvo")
	float SalvoInterval = 0.2f;
	void PrepareSalvo();
	
	int32 CurrentSalvoIndex = 0;
	FTransform RefT;
	FRotator  SpawnRot;
	
};
