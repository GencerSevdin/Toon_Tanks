// Fill out your copyright notice in the Description page of Project Settings.


#include "Tower.h"
#include "BasePawn.h"
#include "Tank.h"
#include "Kismet/GameplayStatics.h"
#include "TimerManager.h"
#include "ToonTankGameMode.h"
void ATower::BeginPlay()
{
	Super::BeginPlay();
	Tank = Cast<ATank>(UGameplayStatics::GetPlayerPawn(this, 0));
	
	GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &ATower::CheckFireConditon, FireRate, true);
	
}
void ATower::CheckFireConditon()
{
	if (Tank == nullptr)
	{
		return;
	}
	if (InFireRange()&& Tank->bAlive == true)
	{
		
		Fire();
	}
}

void ATower::Tick(float DeltaTime)
 {
	Super::Tick(DeltaTime);
	if (InFireRange())
	{
		RotateTurret(Tank->GetActorLocation());
		
	}
	else
	{
			GetTurretMesh() -> SetWorldRotation(
				FMath::RInterpTo(GetTurretMesh()->GetComponentRotation(),
				GetBaseMesh()->GetComponentRotation(),
				DeltaTime,
				2.0f));
	}
 }
void ATower::HandleDestruction()
{
	Super::HandleDestruction();
	Destroy();
	
}

bool ATower::InFireRange()
{
	if (Tank)
	{
		float distance = FVector::Dist(GetActorLocation(), Tank->GetActorLocation());
		if (distance < 2000)
		{
			return true;
		}
	}
	return false; 
}

