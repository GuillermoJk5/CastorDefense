// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/UW_InterfazUsuario.h"
#include "Municion/CajaMunicion.h"

void UUW_InterfazUsuario::ActualizarEnergia(float Energia, float EnergiaMax)
{
	ActualizarBarraDeEnergia(Energia / EnergiaMax);
}

void UUW_InterfazUsuario::ActualizarInventario(TArray<ACajaMunicion*> Cinturon)
{
	for (int i = 0; i < Cinturon.Num(); i++) {
		ACajaMunicion* Caja = Cinturon[i];
		if (Caja) {

			ActualizarBarraDeInventario(true, i, Caja->GetIcono());

		}
		else {

			ActualizarBarraDeInventario(false, i, nullptr);

		}
	}
}

void UUW_InterfazUsuario::OnWidgetShown_Implementation()
{
	Super::OnWidgetShown_Implementation();

	ActualizarEnergia(10,10);
	ActualizarInventario(TArray<ACajaMunicion*>());
}
