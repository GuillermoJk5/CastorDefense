// Fill out your copyright notice in the Description page of Project Settings.


#include "Managers/HUDController.h"
#include "Blueprint/UserWidget.h"
#include "Interfaces/UW_Base.h"
#include "Interfaces/UW_InterfazUsuario.h"
#include <Interfaces/UW_Generador.h>
#include <Interfaces/UW_Inventario.h>

// Sets default values
AHUDController::AHUDController()
{
 	// Set this actor to call Tick() every frame.  You can turn this off to improve performance if you don't need it.
	PrimaryActorTick.bCanEverTick = false;

}

// Called when the game starts or when spawned
void AHUDController::BeginPlay()
{
	Super::BeginPlay();

	if (UUW_Base* Widget= GenerateWidget(FName("Interfaz"))) {

		AlternarWidget(Widget);
	}
	MenuInterfazUsuario = Cast<UUW_InterfazUsuario>(GenerateWidget("Interfaz"));

	MenuInventario = Cast<UUW_Inventario>(GenerateWidget("Inventario"));

	MenuGenerador = Cast<UUW_Generador>(GenerateWidget("Generador"));

}

//Metodos
UUW_Base* AHUDController::GenerateWidget(FName WidgetName)
{
	//Comprobar que no existe ya
	if (UUW_Base* ExistingWidget = GetWidget(WidgetName))
	{
		return ExistingWidget;
	}

	// Buscar la clase registrada
	const TSubclassOf<UUW_Base>* FoundClass = WidgetClasses.Find(WidgetName);
	
	if (!FoundClass || !*FoundClass)
	{
		//Error al encontrar la Clase
		return nullptr;
	}

	// Crear instancia
	UUW_Base* NewWidget = CreateWidget<UUW_Base>(GetOwningPlayerController(),*FoundClass);

	if (!NewWidget)
	{
		//Error al Crearse
		return nullptr;
	}

	// Guardar instancia
	WidgetInstances.Add(WidgetName, NewWidget);

	return NewWidget;
}

UUW_Base* AHUDController::GetWidget(FName WidgetName)
{
	UUW_Base** FoundWidget = WidgetInstances.Find(WidgetName);

	if (FoundWidget && IsValid(*FoundWidget))
	{
		return *FoundWidget;
	}

	return nullptr;
}

void AHUDController::AlternarWidget(UUW_Base* Widget)
{
	if (!Widget->IsInViewport())
	{
		Widget->AddToViewport();
		Widget->SetVisibility(ESlateVisibility::Visible);
		Widget->OnWidgetShown();
	}
	else {

		Widget->SetVisibility(ESlateVisibility::Collapsed);
		Widget->RemoveFromParent();
	}
}

void AHUDController::BorrarInstancia(UUW_Base* Widget)
{
	for (auto It = WidgetInstances.CreateIterator(); It; ++It)
		{
			if (It.Value() == Widget)
			{
					It.RemoveCurrent();
					break;
			}
		}
}


//INTERFAZ
void AHUDController::ActualizarEnergia(float Energia, float EnergiaMax)
{
	MenuInterfazUsuario->ActualizarEnergia( Energia, EnergiaMax);
}

void AHUDController::ActualizarCinturon(TArray<ACajaMunicion*> Cinturon)
{
	MenuInterfazUsuario->ActualizarCinturon(Cinturon);
}


//GENERADOR
void AHUDController::AbrirMenuGenerador(AGenerador* GeneradorObjetivo)
{
	MenuGenerador->AsignarGenerador(GeneradorObjetivo);
	AlternarWidget(MenuGenerador);
}

//INVENTARIO
void AHUDController::AbrirMenuInventario(TMap<ETipoDeLoot, int> InventarioLoot)
{
	ActualizarMenuInventario(InventarioLoot);
	AlternarWidget(MenuInventario);
}

void AHUDController::ActualizarMenuInventario(TMap<ETipoDeLoot, int> InventarioLoot)
{
	MenuInventario->MostrarInventario(InventarioLoot);
}


