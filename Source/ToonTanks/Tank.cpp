// Fill out your copyright notice in the Description page of Project Settings.


#include "Tank.h"

#include "ToonTankPlayerController.h"
#include "Components/InputComponent.h"
#include "Camera/CameraComponent.h"
#include "GameFramework/SpringArmComponent.h"
#include "Kismet/GameplayStatics.h"


ATank::ATank()
{
	SpringArm = CreateDefaultSubobject<USpringArmComponent>(TEXT("Spring Arm"));
	SpringArm->SetupAttachment(RootComponent);
	Camera = CreateDefaultSubobject<UCameraComponent>(TEXT("Camera"));
	Camera->SetupAttachment(SpringArm);
	RocketPod_R = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RocketPod_R"));
	RocketPod_R->SetupAttachment(GetTurretMesh());
	RocketPod_L = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("RocketPod_L"));
	RocketPod_L->SetupAttachment(GetTurretMesh());
	RocketSpawn_R = CreateDefaultSubobject<USceneComponent>(TEXT("RocketSpawn_R"));
	RocketSpawn_L= CreateDefaultSubobject<USceneComponent>(TEXT("RocketSpawn_L"));
	RocketSpawn_R->SetupAttachment(RocketPod_R);
	RocketSpawn_L->SetupAttachment(RocketPod_L);
	
}
void ATank::Move(float Value)
{
	
	DeltaLocation = FVector::ZeroVector;
	DeltaLocation.X = Value  * Speed * UGameplayStatics::GetWorldDeltaSeconds(this);
	AddActorLocalOffset(DeltaLocation, true);
}
void ATank:: SetupPlayerInputComponent(UInputComponent* inputComponent)
{
	Super::SetupPlayerInputComponent(inputComponent); // Calling Parent version of SetupPlayerInputComponent
	inputComponent->BindAxis(TEXT("MoveForward"), this, &ATank::Move);
	inputComponent->BindAxis(TEXT("Turn"), this, &ATank::Turn);
	inputComponent->BindAction(TEXT("Fire"), IE_Pressed, this, &ATank::FirePressed);
	inputComponent->BindAction(TEXT("RocketSalvo"),IE_Pressed, this, &ATank::RocketSalvoPressed);
	
}
void ATank::BeginPlay()
{
	Super::BeginPlay();
	
	TankPlayerController = Cast<AToonTankPlayerController>(GetController());
	


	
	
}
void ATank::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	FHitResult HitResult;
	 if (TankPlayerController)
	 {
	 	TankPlayerController ->GetHitResultUnderCursor(ECollisionChannel::ECC_Visibility, true, HitResult);
	 	//DrawDebugSphere(GetWorld(),HitResult.ImpactPoint, 25.f,12,FColor::Red,false, -1	);
	 	RotateTurret(HitResult.ImpactPoint);
	 }
	
	TurretRotation = GetTurretMesh()->GetComponentRotation();
	LookAtRotation = FRotator(-60, TurretRotation.Yaw, 0.f);
	RefT    = RocketSpawn_L->GetComponentTransform();
	SpawnRot = RocketSpawn_L->GetComponentRotation();
	
	
	
}
void ATank:: Turn(float Value)
{
	DeltaRotation = FRotator::ZeroRotator;
	DeltaRotation.Yaw = Value * RotationSpeed * UGameplayStatics::GetWorldDeltaSeconds(this);
	AddActorLocalRotation(DeltaRotation,true);


}
void ATank::HandleDestruction()
{
	Super::HandleDestruction();
	//Karakterimiz oldugunde tamamen yok etmek yerine onu gizleyebiliriz. Boylece GameMode karakterimizi tutmaya devam eder. Kamera ise sabit kalir.
	SetActorHiddenInGame(true);
	//Tick fonksiyonunu devre disi birak.
	SetActorTickEnabled(false);
	bAlive =false;
}
void ATank::FirePressed()
{
	if (bCanFire)
	{
		Fire();
		bCanFire = false;
		GetWorldTimerManager().SetTimer(FireRateTimerHandle, this, &ATank::ResetCanFire, FireRate, false
			);
	}
}
void ATank::ResetCanFire()
{
	bCanFire = true;
}

void ATank::RocketSalvoPressed()
{
	
	//FRotator RocketPodRot =
	
	RocketSpawner_L();

}




/*void ATank::PrepareSalvo()
{
	// Önceki dizileri temizle
	SalvoSpawnRotations.Empty();

	const int32 NumX     = 4;    // i = 0,50,100,150
	const float SpacingX = 50.f;
	const int32 NumY     = 3;    // j = 0,15,30
	const float SpacingY = 50.f;

	

	for(int32 ix = 0; ix < NumX; ++ix)
	{
		float xOff = ix * SpacingX;
		for(int32 iy = 0; iy < NumY; ++iy)
		{
			float yOff = iy * SpacingY;

			// Sol
			{
				FVector LocalOff(-xOff, +yOff, 0.f);
				SalvoSpawnLocations.Add( RefT.TransformPosition(LocalOff) );
				SalvoSpawnRotations.Add(SpawnRot);
			}
			// Sağ
			{
				FVector LocalOff(-xOff, -yOff, 0.f);
				SalvoSpawnLocations.Add( RefT.TransformPosition(LocalOff) );
				SalvoSpawnRotations.Add(SpawnRot);
			}
		}
	}

	// Sayaç ve timer’ı başlat
	 CurrentSalvoIndex = 0;
	
}
*/


void ATank::RocketSpawner_L()
{
	RocketPos_L = RocketSpawn_L->GetComponentLocation();
	RocketRot_L =RocketPod_L->GetComponentRotation();
	float PodSpace_X = RocketPos_L.X;
	float PodSpace_Y = RocketPos_L.Y;
	for (int32 i = 0; i <= 150; i+= 50)
	{
			for (int32 j = 0; j <= 30; j += 15)
			{
				FVector SpawnLocation(PodSpace_X - i, PodSpace_Y +j, RocketPos_L.Z );
				DrawDebugLine(GetWorld(),SpawnLocation, SpawnLocation + FVector::ForwardVector * 500,FColor::Red,true, 3, 0, 1);
				AProjectile* Projectile_L = GetWorld() -> SpawnActor<AProjectile>(GetProjectileClass(),SpawnLocation ,RocketPod_L->GetComponentRotation()) ;
				Projectile_L->SetOwner(this);
			}
		
	}
	
}




void ATank::Fire()
{
	Super::Fire();
	
	ToonTankGameMode = Cast<AToonTankGameMode>(UGameplayStatics::GetGameMode(this));
	--RemainingAmmo;
	UE_LOG(LogTemp, Warning, TEXT("Ammo Count %f"), RemainingAmmo);
	if (RemainingAmmo == 0)
	{
		
		ToonTankGameMode->ActorDied(this);
		ToonTankGameMode->GameOver(false);
	}

	
}






 


 