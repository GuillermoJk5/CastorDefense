// Fill out your copyright notice in the Description page of Project Settings.


#include "Mapa/Nucleo.h"
#include "Enemigo/Enemigo.h"
#include "ClaseDeUtilidades.h"
#include "Municion/CajaMunicion.h"
#include "ObjetosColocables/Generador.h"

#include "Components/StaticMeshComponent.h"
#include <Kismet/GameplayStatics.h>
#include <Personaje/Personaje.h>

// Sets default values
ANucleo::ANucleo()
{
	MeshComp = CreateDefaultSubobject<UStaticMeshComponent>(TEXT("StaticMesh"));
	RootComponent = MeshComp;

	MeshComp->OnComponentHit.AddDynamic(this, &ANucleo::OnHandleHit);
	//MeshComp->SetCollisionProfileName(TEXT("BlockAllDynamic"));
	MeshComp->SetCanEverAffectNavigation(false);
	MeshComp->SetNotifyRigidBodyCollision(true);
	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;
	EnergiaMax = 200;
	EnergiaRestante = EnergiaMax;
}

float ANucleo::GetVida()
{
	return this->Vida;
}

void ANucleo::SetVida(float InVida)
{
	this->Vida = InVida;
}

float ANucleo::GetEnergiaMax()
{
	return this->EnergiaMax;
}

void ANucleo::SetEnergiaMax(float InEnergiaMax)
{
	this->EnergiaMax = InEnergiaMax;
}

float ANucleo::GetEnergiaRestante()
{
	return this->EnergiaRestante;
}

void ANucleo::SetEnergiaRestante(float InEnergiaRestante)
{
	this->Vida = InEnergiaRestante;
}

TArray<ACajaMunicion*> ANucleo::GetMunicionCreada()
{
	return this->MunicionCreada;
}

void ANucleo::SetMunicionCreada(TArray<ACajaMunicion*> inMunicionCreada)
{
	this->MunicionCreada = inMunicionCreada;
}


// Called when the game starts or when spawned
void ANucleo::BeginPlay()
{
	Super::BeginPlay();

	
	this->SetEnergiaRestante(this->EnergiaMax);

	APlayerController* PlayerController = UGameplayStatics::GetPlayerController(this, 0);
	
	HUDController = Cast<AHUDController>(PlayerController->GetHUD());
	
}

// Called every frame
void ANucleo::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

void ANucleo::OnHandleHit(UPrimitiveComponent* HitComponent, AActor* OtherActor, UPrimitiveComponent* OtherComp, FVector NormalImpulse, const FHitResult& Hit)
{
	AEnemigo* Enemigo = Cast<AEnemigo>(OtherActor);
	if(Enemigo)
	{
		PerderVida(Enemigo->GetDanyo());
		Enemigo->Destruir();

		if (Vida <= 0) {
		
			//PORHACER METODO PERDER
		}

	}
}

void ANucleo::PerderVida(float Danyo){

	this->SetVida(this->Vida - Danyo);

}

bool ANucleo::ActualizarEnergia(float CosteDeEnergia)
{
	EnergiaRestante = (EnergiaRestante + CosteDeEnergia) > EnergiaMax ? EnergiaMax : (EnergiaRestante + CosteDeEnergia);
	
	HUDController->ActualizarEnergia(EnergiaRestante, EnergiaMax);

	return EnergiaRestante >= 0;
}

void ANucleo::GenerarMunicion(AGenerador* Generador, ETipoMunicion TipoMunicion, ETamanyoMunicion TamanyoMunicion, UTexture2D* Icono)
{
	//Si ya tenemos una CajaMunicion Inactiva usamos esa , sino creamos una nueva
	if (MunicionCreada.IsEmpty()) {

		ACajaMunicion* CajaMunicion = GetWorld()->SpawnActorDeferred<ACajaMunicion>(
			ClaseCajaMunicion,
			FTransform(),
			nullptr,
			nullptr,
			ESpawnActorCollisionHandlingMethod::AlwaysSpawn
		);
		if (CajaMunicion) {

			CajaMunicion->SetTipoMunicion(TipoMunicion);
			CajaMunicion->SetTamanyoMunicion(TamanyoMunicion);
			CajaMunicion->SetIcono(Icono);

			CajaMunicion->FinishSpawning(FTransform(FRotator::ZeroRotator, FVector(Generador->GetActorLocation() + Generador->GetActorForwardVector() * 200.0f)));
		}
		

	}else {

			ACajaMunicion* Caja = ObtenerPrimeraMunicion();
			Caja->SetTipoMunicion(TipoMunicion)->SetTamanyoMunicion(TamanyoMunicion)->SetIcono(Icono);
			Caja->SetActorLocation(FVector(Generador->GetActorLocation() + Generador->GetActorForwardVector() * 200.0f));
			UClaseDeUtilidades::ActivarDesactivarActor(Caja, true);

		}

}

//Metodo para la Generacion de Municion
ACajaMunicion* ANucleo::ObtenerPrimeraMunicion()
{

	if (MunicionCreada.IsEmpty())
	{
		return nullptr;
	}

	ACajaMunicion* Caja = MunicionCreada[0];

	MunicionCreada.RemoveAt(0);

	return Caja;
}

