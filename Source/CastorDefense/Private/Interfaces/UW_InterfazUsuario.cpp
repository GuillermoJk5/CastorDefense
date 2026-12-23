// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/UW_InterfazUsuario.h"
#include "Municion/CajaMunicion.h"
#include "Components/Image.h"

void UUW_InterfazUsuario::ActualizarEnergia(float Energia, float EnergiaMax)
{
	PB_Energia->SetPercent(Energia / EnergiaMax);
}

void UUW_InterfazUsuario::ActualizarCinturon(TArray<ACajaMunicion*> Cinturon)
{
	for (int i = 0; i < Cinturon.Num(); i++) {

		ACajaMunicion* Caja = Cinturon[i];

		if (Caja) {

			HuecosCinturon[i]->SetBrushFromTexture(Caja->GetIcono());
			HuecosCinturon[i]->SetVisibility(ESlateVisibility::Visible);
			
		}
		else{

			HuecosCinturon[i]->SetVisibility(ESlateVisibility::Hidden);

		}
	}
}

void UUW_InterfazUsuario::OnWidgetShown()
{
	Super::OnWidgetShown();

	HuecosCinturon = {Cinturon1,Cinturon2,Cinturon3,Cinturon4};
	ActualizarEnergia(10,10);
	ActualizarCinturon(TArray<ACajaMunicion*>());
	
}
