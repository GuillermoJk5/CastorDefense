// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/UW_Generador.h"
#include "Components/Button.h"
#include "ObjetosColocables/Generador.h"
#include "Municion/CajaMunicion.h"
#include "Managers/HUDController.h"


void UUW_Generador::NativeConstruct()
{
    Super::NativeConstruct();

    if (BT_MBalas)
    {
        BT_MBalas->OnClicked.AddUniqueDynamic(this, &UUW_Generador::OnBT_MBalasClicked);
    }

    if (BT_MEnergia)
    {
        BT_MEnergia->OnClicked.AddUniqueDynamic(this, &UUW_Generador::OnBT_MEnergiaClicked);
    }

    if (BT_Salir)
    {
        BT_Salir->OnClicked.AddUniqueDynamic(this, &UUW_Generador::OnBT_SalirClicked);
    }

}

void UUW_Generador::OnBT_MBalasClicked()
{
    GeneradorObjetivo->FabricarMunicion(ETipoMunicion::Balas, ETamanyoMunicion::Pequenya, *IconosDeMuniciones.Find("Balas"));
}

void UUW_Generador::OnBT_MEnergiaClicked()
{
    GeneradorObjetivo->FabricarMunicion(ETipoMunicion::Energia, ETamanyoMunicion::Pequenya, *IconosDeMuniciones.Find("Energia"));
}

void UUW_Generador::OnBT_SalirClicked()
{
    LimpiarGenerador();
    //HUD->BorrarInstancia(this);
    HUD->AlternarWidget(this);
}

void UUW_Generador::AsignarGenerador(AGenerador* Generador)
{
    GeneradorObjetivo = Generador;
}

void UUW_Generador::LimpiarGenerador()
{
    GeneradorObjetivo = nullptr;
}
