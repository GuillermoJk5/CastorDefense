// Fill out your copyright notice in the Description page of Project Settings.


#include "Interfaces/InventarioSlotItem.h"
#include "Engine/Texture2D.h"

void UInventarioSlotItem::Inicializar(const FDatosLoot& Datos, int NuevaCantidad)
{
    TipoLoot = Datos.TipoLoot;
    Nombre = FText::FromString(Datos.Nombre);
    Icono = Datos.Icono;
    Descripcion = FText::FromString(Datos.Descripcion);
    Cantidad = NuevaCantidad;

}

UTexture2D* UInventarioSlotItem::GetIcono()
{
    return Icono;
}


