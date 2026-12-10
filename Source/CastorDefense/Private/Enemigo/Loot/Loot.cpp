// Fill out your copyright notice in the Description page of Project Settings.
#include "Enemigo/Loot/Loot.h"
#include <Kismet/GameplayStatics.h>
#include <Personaje/Personaje.h>
#include "ClaseDeUtilidades.h"



// Sets default values
ALoot::ALoot()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}
bool ALoot::GetActivo()
{
	return Activo;
}
void ALoot::SetActivo(bool InActivo)
{
	Activo = InActivo;
}
/*
ETipoDeLoot ALoot::GetTipoDeLoot(){
	return this->TipoLoot;
}

void  ALoot::SetTipoDeLoot(ETipoDeLoot InTipoDeLoot){
	this->TipoLoot = InTipoDeLoot;
}

uint8 ALoot::GetCantidad() {
	return this->Cantidad;
}

void ALoot::SetCantidad(uint8 InCantidad) {
	this->Cantidad = InCantidad;
}
*/
TMap<ETipoDeLoot, uint8> ALoot::GetDatosDelLoot()
{
	return this->DatosDelLoot;
}

void ALoot::SetDatosDelLoot(ETipoDeLoot Tipo, uint8 Cant)
{
	DatosDelLoot.Add(Tipo,Cant);
}

void ALoot::Activar(bool si)
{
	if (si) {
		
		UClaseDeUtilidades::ActivarDesactivarActor(this, true);
		SetActivo(true);
	}
	else {

		SetActivo(false);
		UClaseDeUtilidades::ActivarDesactivarActor(this, false);
		SetActorLocation(FVector(0, 0, -1000));
	}
}

// Called when the game starts or when spawned
void ALoot::BeginPlay()
{
	Super::BeginPlay();

	UClaseDeUtilidades::ActivarDesactivarActor(this,false);
	
}

// Called every frame
void ALoot::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

	if (Activo) {

		APersonaje* Player = Cast<APersonaje>(UGameplayStatics::GetPlayerPawn(GetWorld(), 0));

		if (IsValid(Player))
		{
			FVector PosicionJugador = Player->GetActorLocation();


			//Ir retocando la velocidad y tmb se puede usar FMath::VInterpContinueTo
			FVector NuevaPosicion = FMath::VInterpTo(
				GetActorLocation(),
				PosicionJugador,
				DeltaTime,
				1.0f
			);

			SetActorLocation(NuevaPosicion);
		}

	}

}

