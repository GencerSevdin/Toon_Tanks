// Fill out your copyright notice in the Description page of Project Settings.

#pragma once
#include "Projectile.h"
#include "CoreMinimal.h"
#include "GameFramework/Pawn.h"
#include "BasePawn.generated.h"



UCLASS()
class TOONTANKS_API ABasePawn : public APawn
{

public:
	// Sets default values for this pawn's properties
	ABasePawn();
	void HandleDestruction();
	
protected:
	void RotateTurret(FVector LookAtTarget);
	void Fire();
private:
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	class UBoxComponent* BoxComp;	GENERATED_BODY()

	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* BaseMesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	UStaticMeshComponent* TurretMesh;
	UPROPERTY(VisibleAnywhere, BlueprintReadOnly, Category = "Components", meta = (AllowPrivateAccess = "true"))
	USceneComponent* ProjectileSpawnPoint;
	FVector ProjectileLocation;
	FRotator ProjectileRotation;
	UPROPERTY(EditDefaultsOnly, Category = "Combat")
	TSubclassOf<class AProjectile> ProjectileClass;
	UPROPERTY(EditAnywhere, Category = "Combat")
	class UParticleSystem* Deadparticles;
	UPROPERTY(EditAnywhere, Category = "Combat")
	class USoundBase* DeadSound;
	UPROPERTY(EditAnywhere, Category = "Combat")
	TSubclassOf<class UCameraShakeBase> DeathCameraShakeClass;
	
public:
	UFUNCTION(BlueprintCallable)
	UStaticMeshComponent* GetBaseMesh() const;
	UFUNCTION(BlueprintCallable)
	UStaticMeshComponent* GetTurretMesh() const;
	UBoxComponent* GetBoxComp() const;
	TSubclassOf<class AProjectile> GetProjectileClass() const;
};
