// Fill out your copyright notice in the Description page of Project Settings.


#include "ObjetosColocables/Generador.h"
#include "Municion/CajaMunicion.h"
#include "Managers/HUDController.h"
#include <Kismet/GameplayStatics.h>
#include "Mapa/Nucleo.h"
#include "ClaseDeUtilidades.h"


void AGenerador::BeginPlay()
{
	Super::BeginPlay();

	APlayerController* PC = UGameplayStatics::GetPlayerController(this, 0);
	HUD = Cast<AHUDController>(PC->GetHUD());
}

AGenerador::AGenerador()
{
	this->CosteDeEnergia = 5;
}

void AGenerador::Interactuar()
{
	HUD->AbrirMenuGenerador(this);
}

void AGenerador::FabricarMunicion(ETipoMunicion Tipo, ETamanyoMunicion Tamanyo, UTexture2D* Icono)
{
	Nucleo->GenerarMunicion(this, Tipo, Tamanyo, Icono);
}
