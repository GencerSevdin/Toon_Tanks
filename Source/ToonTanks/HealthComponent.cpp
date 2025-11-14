// Fill out your copyright notice in the Description page of Project Settings.


#include "HealthComponent.h"


// Sets default values for this component's properties
UHealthComponent::UHealthComponent()
{
	// Set this component to be initialized when the game starts, and to be ticked every frame.  You can turn these features
	// off to improve performance if you don't need them.
	PrimaryComponentTick.bCanEverTick = true;
	
	// ...
}


// Called when the game starts
void UHealthComponent::BeginPlay()
{
	Super::BeginPlay();
	Health = MaxHealth;
	/*Health komponentine sahip karakter bir hasar aldiginda OnTakeAnyDamage olayini gerceklestiren MultiCast Delegate 
	yapisi ile DamageTaken fonksiyonunu cagiriyor.*/ 
	GetOwner()->OnTakeAnyDamage.AddDynamic(this,&UHealthComponent::DamageTaken);
	ToonTankGameMode = Cast <AToonTankGameMode>(UGameplayStatics::GetGameMode(this));
	// ...
	
}


// Called every frame
void UHealthComponent::TickComponent(float DeltaTime, ELevelTick TickType, FActorComponentTickFunction* ThisTickFunction)
{
	Super::TickComponent(DeltaTime, TickType, ThisTickFunction);

	// ...
}
void UHealthComponent::DamageTaken(AActor* DamagedActor, float Damage, const UDamageType* DamageType,
	class AController* Instigator,
	AActor* DamageCauser)
{
	
	if (Health > 0)
	{
		Health -= Damage;
		UE_LOG(LogTemp,Display,TEXT(" Damaged Actor: %s Health = %f"),*DamagedActor->GetActorNameOrLabel() ,Health);
	}
	if (Health <= 0 && ToonTankGameMode)
	{
		/* ToonkTankGameMode sinifinda yer alan ActorDied fonksiyonunda AActor* turunde DeadActor isimli degisken paramet-
		 * resi mevcut. Health komponentine sahip karakterin OnTakeAnyDamage MultiCastDelegate yapisiyla bu fonksyon cag-
		 * -rilarak hasar almasi saglaniyor. Eger Health degiskeni sifira esitlenir veya altina duserse GameMode icerisin
		 * deki ActorDied fonksiyonu cagirilarak bu fonksiyonda yer alan DamagedActor parametresi gonderiliyor. */
		ToonTankGameMode->ActorDied(DamagedActor);
	}
}














































