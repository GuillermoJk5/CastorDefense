// Fill out your copyright notice in the Description page of Project Settings.


#include "Municion/CajaMunicion.h"


// Sets default values
ACajaMunicion::ACajaMunicion()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = true;

}

ACajaMunicion::ACajaMunicion(ETipoMunicion InTipoMunicion, ETamanyoMunicion InTamanyoMunicion, UTexture2D* InIcono)
{
	TipoMunicion = InTipoMunicion;
	TamanyoMunicion = InTamanyoMunicion;
	Icono = InIcono;
}

ETipoMunicion ACajaMunicion::GetTipoMunicion()
{
	return this->TipoMunicion;
}

ACajaMunicion* ACajaMunicion::SetTipoMunicion(ETipoMunicion InTipoMunicion)
{
	this->TipoMunicion = InTipoMunicion;
	return this;
}

ETamanyoMunicion ACajaMunicion::GetTamanyoMunicion()
{
	return this->TamanyoMunicion;
}

ACajaMunicion* ACajaMunicion::SetTamanyoMunicion(ETamanyoMunicion InTamanyoMunicion)
{
	this->TamanyoMunicion = InTamanyoMunicion;
	return this;
}

UTexture2D* ACajaMunicion::GetIcono()
{
	return this->Icono;
}

ACajaMunicion* ACajaMunicion::SetIcono(UTexture2D* InIcono)
{
	this->Icono = InIcono;
	return this;
}



// Called when the game starts or when spawned
void ACajaMunicion::BeginPlay()
{
	Super::BeginPlay();
	//FALTA  emparentar, ya que la funcionalidad es mas del blueprint que de c++ - GenerarTipoMunicion();
}

// Called every frame
void ACajaMunicion::Tick(float DeltaTime)
{
	Super::Tick(DeltaTime);

}

