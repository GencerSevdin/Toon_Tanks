// Fill out your copyright notice in the Description page of Project Settings.


#include "BasePawn.h"

#include "Components/BoxComponent.h"
#include "Components/CapsuleComponent.h"
#include "Kismet/GameplayStatics.h"



// Sets default values
ABasePawn::ABasePawn()
{
 	// Set this pawn to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	BoxComp =  CreateDefaultSubobject<UBoxComponent>(TEXT("CapsuleCollider"));
	RootComponent = BoxComp;
	BaseMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Base Mesh"));
	BaseMesh->SetupAttachment(BoxComp);
	TurretMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("Turret Mesh"));
	TurretMesh->SetupAttachment(BaseMesh);
	ProjectileSpawnPoint = CreateDefaultSubobject<USceneComponent>(TEXT("Spawn Point"));
	ProjectileSpawnPoint->SetupAttachment(TurretMesh);
 }
void ABasePawn::HandleDestruction()
{
	if (Deadparticles)
	{
		UGameplayStatics::SpawnEmitterAtLocation(this, Deadparticles, GetActorLocation(), FRotator::ZeroRotator);
	
	}
	if (DeadSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, DeadSound, GetActorLocation());
	}
	if (DeathCameraShakeClass)
	{
		GetWorld()->GetFirstPlayerController()->ClientStartCameraShake(DeathCameraShakeClass);
	}
}

void ABasePawn::RotateTurret(FVector LookAtTarget)
{
	FVector ToTarget = LookAtTarget - TurretMesh->GetComponentLocation();
	FRotator LookAtRotation =  FRotator(0.f, ToTarget.Rotation().Yaw, 0.f);
	TurretMesh->SetWorldRotation(FMath::RInterpTo(TurretMesh->GetComponentRotation(),
											LookAtRotation,
											UGameplayStatics::GetWorldDeltaSeconds(this),
											5.f)
											);
	
	
}

void ABasePawn::Fire()
{
	//Merminin konumu ve rotasyon bilgilerini gir
	ProjectileLocation = ProjectileSpawnPoint->GetComponentLocation();
	ProjectileRotation = ProjectileSpawnPoint->GetComponentRotation();
	// Kendini tekrar eden mermi yapisini olustur ve
	// Projectile.cpp uzerinde hasar verdirmek icin Projectile degiskeninde sakla.
	//auto ifadesi Projectile degiskeninin turunu otomatik olarak saklar.
	AProjectile* Projectile = GetWorld() -> SpawnActor<AProjectile>(ProjectileClass, ProjectileLocation, ProjectileRotation);
	//Merminin ciktigi pawn'i yine merminin sahibi olarak ata.
	//Cunku Projectile dosyasinda ApplyingDamage fonksiyonunu kullanabilmek icin hasar veren merminin sahibinin -
	//parametre olarak bildirilmesi gerekiyor.
	Projectile->SetOwner(this);
	
	
}
UStaticMeshComponent* ABasePawn::GetBaseMesh() const
{
		return BaseMesh;

}
UStaticMeshComponent* ABasePawn::GetTurretMesh() const
{
	return  TurretMesh;
}
UBoxComponent* ABasePawn::GetBoxComp() const
{
	
	return BoxComp;	
}

TSubclassOf<class AProjectile> ABasePawn::GetProjectileClass() const
{
	return ProjectileClass;
}



 
