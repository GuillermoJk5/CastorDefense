// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjetosColocables/Torretas/Torreta.h"
#include "Enemigo/Enemigo.h"
#include "TimerManager.h"
#include "ObjetosColocables/Torretas/CargadorTorretas.h"
#include "Mapa/Nucleo.h"

//PARA CAMBIAR MATERIALES
#include "Components/StaticMeshComponent.h"
#include "Materials/MaterialInterface.h"

#include "Components/ArrowComponent.h"
#include "Components/SphereComponent.h"
#include "Kismet/KismetMathLibrary.h"
#include <Kismet/GameplayStatics.h>

ATorreta::ATorreta()
{
	UArrowComponent* OrientacionArrow = CreateDefaultSubobject<UArrowComponent>(TEXT("OrientacionArrow"));
	RootComponent = OrientacionArrow;

	AreaDeteccion = CreateDefaultSubobject<USphereComponent>(TEXT("AreaDeteccion"));
	AreaRango = CreateDefaultSubobject<USphereComponent>(TEXT("AreaRango"));
	AC_CargadorTorreta = CreateDefaultSubobject<UCargadorTorretas>(TEXT("AC_CargadorTorreta"));

	AreaDeteccion->SetupAttachment(OrientacionArrow);
	AreaRango->SetupAttachment(OrientacionArrow);

	this->CosteDeEnergia = 100;
}

AEnemigo* ATorreta::GetObjetivo()
{
	return this->Objetivo;
}

void ATorreta::SetObjetivo(AEnemigo* InObjetivo)
{
	this->Objetivo = InObjetivo;
}

TArray<AEnemigo*> ATorreta::GetEnRango()
{
	return this->EnRango;
}

void ATorreta::SetEnRango(TArray<AEnemigo*> InEnRango)
{
	this->EnRango = InEnRango;
}


UCargadorTorretas* ATorreta::GetCargadorTorreta()
{
	return this->AC_CargadorTorreta;
}

void ATorreta::SetCargadorTorreta(UCargadorTorretas* InAC_CargadorTorreta)
{
	this->AC_CargadorTorreta = InAC_CargadorTorreta;
}

USphereComponent* ATorreta::GetAreaDeteccion()
{
	return this->AreaDeteccion;
}

void ATorreta::SetAreaDeteccion(USphereComponent* InAreaDeteccion)
{
	this->AreaDeteccion = InAreaDeteccion;
}

USphereComponent* ATorreta::GetAreaRango()
{
	return this->AreaRango;
}

void ATorreta::SetAreaRango(USphereComponent* InAreaRango)
{
	this->AreaRango = InAreaRango;
}


FTimerHandle ATorreta::GetTiempoProximoDisparo()
{
	return this->TiempoProximoDisparo;
}

void ATorreta::SetTiempoProximoDisparo(FTimerHandle InTiempoProximoDisparo)
{
	this->TiempoProximoDisparo = InTiempoProximoDisparo;
}

void ATorreta::OnOverlapBegin(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex, bool bFromSweep, const FHitResult& SweepResult)
{
	if (this->Activada) {

		if (AEnemigo* Enemigo = Cast<AEnemigo>(OtherActor)) {
			EnRango.Add(Enemigo);
			if (!Objetivo) {
				Objetivo = Enemigo;
				GetWorldTimerManager().SetTimer(
					TiempoProximoDisparo,
					this,
					&ATorreta::Disparar, //Valorar LLamar al metodo de disparo de el component directamente
					1.f,
					true
				);
			}

		}
	}
}

void ATorreta::OnOverlapEnd(UPrimitiveComponent* OverlappedComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, int32 OtherBodyIndex)
{
	if (this->Activada) {
		if (AEnemigo* Enemigo = Cast<AEnemigo>(OtherActor)) {
			EnRango.Remove(Enemigo);
			if (!EnRango.IsEmpty()) {
				Objetivo = EnRango[0];
			}
			else {
				Objetivo = nullptr;
				GetWorldTimerManager().ClearTimer(TiempoProximoDisparo);
			}
		}
	}
}

void ATorreta::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (!this->Activada) return;
	
	if (!Objetivo) return;

	SetActorRotation(FRotator(0.f, UKismetMathLibrary::FindLookAtRotation(GetActorLocation(), Objetivo->GetActorLocation()).Yaw, 0.f));
	
}

void ATorreta::ObjetivoSaldraDeArea()
{
	EnRango.Remove(Objetivo);

	if (!EnRango.IsEmpty()) {
		Objetivo = EnRango[0];
		Disparar();
	}
	else {
		Objetivo = nullptr; 
		GetWorldTimerManager().ClearTimer(TiempoProximoDisparo);
	}
}

void ATorreta::Recargar(TArray<ACajaMunicion*> CajaMunicion )
{
	AC_CargadorTorreta->Recargar(CajaMunicion);
}

void ATorreta::Disparar()
{
	AC_CargadorTorreta->Disparo();
}

void ATorreta::DesActivar(bool Activar)
{
	Super::DesActivar(Activar);

	UStaticMeshComponent* Mesh = this->FindComponentByClass<UStaticMeshComponent>();

	if (Mesh && !Activar)
	{
		// Cambiar el material del índice 0
		Mesh->SetMaterial(0, Materiales[0]);
		Cast<UStaticMeshComponent>(Mesh->GetChildComponent(0))->SetMaterial(0,Materiales[0]);
	}
}


void ATorreta::BeginPlay()
{
	Super::BeginPlay();

	AC_CargadorTorreta = GetComponentByClass<UCargadorTorretas>();

	AreaDeteccion->OnComponentBeginOverlap.AddDynamic(this, &ATorreta::OnOverlapBegin);
	AreaDeteccion->OnComponentEndOverlap.AddDynamic(this, &ATorreta::OnOverlapEnd);

}

