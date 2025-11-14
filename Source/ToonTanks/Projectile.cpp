// Fill out your copyright notice in the Description page of Project Settings.


#include "Projectile.h"
#include "Kismet/GameplayStatics.h"
#include "Particles/ParticleSystemComponent.h"


// Sets default values
AProjectile::AProjectile()
{
 	//Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;
	ProjectileMesh = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("ProjectileMesh"));
	RootComponent = ProjectileMesh;
	ProjectileMovementComponent = CreateDefaultSubobject<UProjectileMovementComponent>(TEXT("ProjectileMovementComponent"));
	ProjectileMovementComponent->UpdatedComponent = ProjectileMesh;
	ProjectileMovementComponent->InitialSpeed = 2600.f;
	ProjectileMovementComponent -> MaxSpeed = 2600.f;
	TraceProjectileParticles = CreateDefaultSubobject<UParticleSystemComponent>(TEXT("Smoke Trail"));
	TraceProjectileParticles->SetupAttachment(RootComponent);
	
}

// Called when the game starts or when spawned
void AProjectile::BeginPlay()
{	
	Super::BeginPlay();
	//ProjectileMesh herhangi bir carpisma gerceklestiginde dinamik olarak OnHit fonksiyonunu cagiriyor
	// Bu yapiya Multicast Delegate ismi veriliyor.
	ProjectileMesh ->OnComponentHit.AddDynamic(this, &AProjectile::OnHit);
	if (LaunchSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, LaunchSound, GetActorLocation());
	}
	
	
}
 
// Called every frame
void AProjectile::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);
	
}
void AProjectile:: OnHit(UPrimitiveComponent* HitComp, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
//OtherActor: Vurulan aktor
//OtherComp: Baska bir aktorun statik mesh'ine carpma olayi gerceklesirse OtherComp carpilan aktorun statik mesh degerini alacak
/*NormalImpulse: Eger fizik simulatoru aktif edersek, fizik motoru carpismay tepki olarak bir itki uygulayacaktir.
 NormalImpulse degeri, bu tepkinin FVector turunde yonunu ve buyuklugunu saklayan deger olacak */
//Hit : Bir carpisma gerceklestiginde carpisma ile ilgili olarak FHitResult struct yapisinda cesitli degerleri sakyacak.
{
	AActor* MyOwner = GetOwner();
	if (MyOwner == nullptr)
	{
		Destroy();
		return;
	}
	AController* MyOwnerInstigator = MyOwner->GetInstigatorController();
	UClass* DamageTypeClass = UDamageType::StaticClass();
	
	if (OtherActor && OtherActor!=MyOwner)
	{
		UGameplayStatics::ApplyDamage(OtherActor, Damage, MyOwnerInstigator,this,DamageTypeClass);
		if (HitParticles)
		{
			UGameplayStatics::SpawnEmitterAtLocation(this, HitParticles, GetActorLocation(), FRotator::ZeroRotator);
		}
		
	}
	if (HitSound)
	{
		UGameplayStatics::PlaySoundAtLocation(this, HitSound, GetActorLocation());
	}
	if (HitCameraShakeClass)
	{
		GetWorld()->GetFirstPlayerController()->ClientStartCameraShake(HitCameraShakeClass);
	}
	Destroy();

	
}
	